r"""Build a source file and check every function marked with @match against the exe.

Usage:  python tools\verify.py src\file.cpp [--record] [--brief] [--obj PATH]

Mark each function in the source with a line that starts (after whitespace) with // @match:
    // @match ADDRESS SIZE NAME_PART [FriendlyName]
A @match token anywhere else in a line is ignored.
e.g.   // @match 00449d90 20 Set@C@@ C::SetPtrField
NAME_PART is any piece of the compiler's decorated name that identifies the function
(run  python tools\matchcheck.py OBJ ?  to list the decorated names).

--record   for every exact match, write data\verified.csv (source and byte hashes) and
           data\symbols.csv (symbols referenced, with their original addresses), and set
           the status to matched (or, for a tagged function, matched_asm / matched_hint; see
           tools\match.py). The record holds the exact flags of the build (config.ini, or
           the file's own  // @flags  line), the cl version, and raw = yes/no (raw-offset
           constructs in the function, see tools\match.py; this changes no status).
           A match whose symbols conflict with data\symbols.csv (one name, two addresses, or
           one address, two names; see tools\symcheck.py) is refused and not recorded.
--brief    print only the result table, and for each mismatch the first differing
           instruction with 3 instructions of context (needs capstone)
--obj      skip the build and use an existing .obj (not allowed with --record)

Size rules (a function that breaks one is a failed attempt and is never recorded):
  1. SIZE must equal the size in data\status.csv, or be smaller when the original bytes
     from ADDRESS+SIZE to ADDRESS+status size are all int3/nop padding (at most 15 bytes).
  2. The compiled function, without trailing int3/nop padding, must be exactly SIZE bytes
     (it is never cut down to SIZE).

Guardrails (tools\match.py):
  - sources containing __asm/_emit/naked (or noinline) without a tag are rejected
  - a failed check counts as an attempt only when the function's own source segment (its
    @match line to the next @match line, CRLF normalised) differs from the segment at its
    last counted attempt (hash in data\attempts.csv); at 6 attempts the function is set to near
  - tail rule: the original range must end with ret / ret imm16 / jmp / int3, or a call
    followed by padding (also when it ends exactly on a 16-byte boundary), or with a switch
    jump table after its last ret/jmp (tools\match.py jump_table: npad filler, 4-byte entries
    pointing at instruction starts inside the function; SIZE counts the table, and our table's
    relocations must point at the same offsets, matchcheck.table_check)
"""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib, matchcheck, status, match, symcheck


def obj_function(obj_path, part, size=None):
    """(data, mask) of the whole compiled function without trailing int3/nop padding, as
    matchcheck compares it (never cut to `size`; the argument is kept for old callers)."""
    obj = tslib.Obj(open(obj_path, 'rb').read())
    found, _ = obj.find_function(part)
    if found is None:
        return None, None
    sec, start, end = found
    data, mask = tslib.masked(sec, start, end)
    n = tslib.trimmed_len(data, mask)
    return data[:n], mask[:n]


def main():
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return 2
    src = a[0]
    rec, brief = '--record' in a, '--brief' in a
    if rec and '--obj' in a:
        print('--record cannot be used with --obj: a match is recorded only from a fresh build.')
        return 2
    ok_src, hints = match.scan_source(src)
    if not ok_src:
        return 3
    cfg = tslib.load_config()
    if '--obj' in a:
        obj = a[a.index('--obj') + 1]
    else:
        obj = os.path.join(cfg['paths']['build_dir'], os.path.splitext(os.path.basename(src))[0] + '.obj')
        bat = os.path.join(tslib.HERE, 'build.bat')
        r = subprocess.run('"%s" "%s"' % (bat, src), shell=True,
                           stdout=subprocess.DEVNULL if brief else None)
        if r.returncode != 0:
            print('\nThe build failed%s.' % (' (run without --brief to see the messages)' if brief else ', see the compiler messages above'))
            return 1
    clv = match.cl_version(os.path.splitext(obj)[0] + '.clver')
    if rec and not clv:
        print('\nThe build left no compiler banner (%s); cannot record the cl version.'
              % (os.path.splitext(obj)[0] + '.clver'))
        return 1
    ms = match.marks(src)
    if not ms:
        print('No "// @match ADDRESS SIZE NAME" lines found in', src)
        return 2
    exe = tslib.original_exe(cfg)
    rows = status.load()
    flags = match.flags_used(os.path.splitext(obj)[0] + '.flags')
    if rec and not flags:
        print('\nThe build left no flags file (%s); cannot record the flags.'
              % (os.path.splitext(obj)[0] + '.flags'))
        return 1
    raws = match.raw_counts(src)
    ok = n_hint = n_rec = 0
    refused = []                # (address, name part, conflict texts): matched but not recorded
    failed = {}                # address -> result text (one attempt per address per run)
    matched_addrs = set()
    details = []
    print('\n%-10s %-5s %-28s %s' % ('address', 'size', 'function', 'result'))
    for idx, (ln, addr, size, part, friendly) in enumerate(ms):
        va = int(addr, 16)
        st, nd = matchcheck.check(obj, part, va, size, exe, quiet=True)
        res = {'match': 'EXACT MATCH', 'near': 'near: %s bytes differ' % nd,
               'differ': 'differs: %s bytes' % nd, 'size': '',
               'error': 'function not found in the object'}[st]
        if st == 'size':
            ours, _ = obj_function(obj, part)
            res = 'size: ours %d bytes, @match %d' % (len(ours), size)
        bad_size = match.size_rule(addr, size, rows, exe)
        if bad_size:
            st, res = 'sizerule', bad_size
        h = hints.get(idx, [])
        if st == 'match' and h:
            res = 'MATCH WITH HINT (%s)' % '; '.join(h)
        print('%-10s %-5s %-28s %s' % (addr, size, part[:28], res))
        if st == 'match':
            ok += 1
            matched_addrs.add(addr)
            if h:
                n_hint += 1
            if rec:
                pairs = match.obj_symbol_pairs(obj, part, va, size, exe)
                clash = symcheck.conflicts_for(addr, pairs)
                if clash:
                    refused.append((addr, part, clash))
                    continue
                data, mask = obj_function(obj, part)
                stt = match.match_status(h)
                match.record(addr, stt, 'obj', src, part, size, match.sha256_masked(data, mask), flags, h, clv,
                             raws.get(idx, 0))
                if raws.get(idx):
                    print('%-10s       raw-offset constructs: %d (recorded raw=yes)' % (addr, raws[idx]))
                symcheck.replace(addr, pairs)
                match.apply_result(rows, addr, stt, friendly or part)
                n_rec += 1
        else:
            failed.setdefault(addr, res)
            if brief and st not in ('error', 'sizerule'):
                data, mask = obj_function(obj, part)
                fd = match.obj_first_diff(data, mask, exe.read(va, max(size, len(data))), va) if data else None
                if fd:
                    k, ours, theirs = fd
                    details.append('%s %s: first difference at instruction %d   (original | ours)' % (addr, part, k))
                    details += match.context_diff(theirs, ours, k, 3, a_base=va)
    # attempts: once per address per run, only for addresses not matched by any variant
    # (counted only when the function's own source segment changed since its last counted attempt)
    capped, unchanged = [], []
    segs = match.segment_hashes(src)
    for addr, res in failed.items():
        if addr in matched_addrs:
            continue
        n, counted = match.bump_attempt(rows, addr, res, segs.get(addr, match.NO_SEGMENT))
        if not counted:
            if n:
                unchanged.append(addr)
            continue
        if n >= match.ATTEMPT_CAP:
            capped.append((addr, n))
    status.save(rows)
    if details:
        print()
        for l in details:
            print(l)
    if unchanged:
        print('\nNot counted as attempts (source segment unchanged since the last counted attempt): %s'
              % ', '.join(unchanged))
    for addr, n in capped:
        print('\nATTEMPT CAP: %s has %d failed attempts (cap %d); status set to near. Move on.' % (addr, n, match.ATTEMPT_CAP))
    for addr, part, clash in refused:
        print('\nREFUSED to record %s %s: it matches, but its symbols conflict with data\\symbols.csv:' % (addr, part))
        for t in clash:
            print('  ' + t)
        print('  Use one name per original address (and one address per name), then record again.')
    if rec:
        print('\nRecorded %d match(es) in data\\verified.csv, data\\symbols.csv and data\\status.csv%s' %
              (n_rec, ' (%d tagged: matched_asm / matched_hint)' % n_hint if n_hint else ''))
    if n_hint:
        print('Tagged functions (matched_asm for ASM_ALLOWED, else matched_hint; not plain matched):')
        for idx, m in enumerate(ms):
            if hints.get(idx) and m[1] in matched_addrs:
                print('  %s %s: %s' % (m[1], m[3], '; '.join(hints[idx])))
    print('\n%d of %d match.' % (ok, len(ms)))
    if not brief and ok < len(ms):
        print('For a mismatch, run:  python tools\\matchcheck.py %s FUNCTION_NAME ADDRESS --size SIZE' % obj)
    return 0 if ok == len(ms) and not refused else 1


if __name__ == '__main__':
    sys.exit(main())
