r"""Rebuild every source file and re-check every function marked matched, matched_hint or
matched_asm.

Usage:  python tools\reverify.py [--backfill-symbols]

Run it at the end of each batch. For each function whose status is matched,
matched_hint or matched_asm in data\status.csv it reports:
  NO RECORD          no entry in data\verified.csv (status was set without verification)
  SOURCE MISSING     the recorded source file is gone
  SOURCE NOT REBUILT the recorded source is not directly in src\ or src\ltcg\, so this
                     tool never builds it (reported for every record in data\verified.csv)
  SOURCE CHANGED     the source's SHA-256 differs from the recorded one
  NO LONGER MATCHES  the rebuilt function differs from the original
  HINT CHANGED       the tags now give another status (matched / matched_hint /
                     matched_asm) than the recorded one
  SIZE MISMATCH      the size rules fail: the recorded size differs from data\status.csv
                     (unless the gap in the original is int3/nop padding of at most 15
                     bytes), or the rebuilt function (without trailing int3/nop padding)
                     is not exactly the recorded size, or (for every record, independent
                     of data\status.csv) the original bytes after address+size up to the
                     next 16-byte boundary are not all int3/nop padding
  FLAGS CHANGED      the flags the source was just rebuilt with (config.ini, or its own
                     // @flags line) differ from the flags in its record
  bytes changed      still matches, but the compiled bytes' hash differs (informational)
  NO SYMBOL RECORD   no rows in data\symbols.csv for the function
  SYMBOLS CHANGED    the symbols the rebuilt function refers to (or their original
                     addresses) differ from its rows in data\symbols.csv
  SYMBOL CONFLICT    data\symbols.csv pairs one name with two addresses, or one address
                     with two names (tools\symcheck.py)
Info lines also name records whose cl is empty or differs from the current build's cl,
and give the number of records with raw=yes (raw-offset constructs; no status change).
Another info line gives the bytes and functions with status matched as a share of the
Saber region (region saber in data\status.csv; matched_hint/matched_asm not counted).
An info table lists the recorded flag sets by address range (neighbouring records with the
same compile flags merged, /GL and the LTCG link flags left out), so odd flag sets stand out.
The size rules include the tail rule (tools\match.py tail_rule): the original range must end
with ret / ret imm16 / jmp / int3, or a call followed by padding, or with a switch jump table
after its last ret/jmp that tools\match.py jump_table accepts (the re-check then compares our
table's entries too).
It also reports source files that fail the guardrail scan or do not build.
It changes nothing, except with --backfill-symbols: then functions that re-verify and
have no rows in data\symbols.csv get them from the fresh build (one-off migration).
Exit code 0 = all good, 1 = problems found.
"""
import os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib, status, match, matchcheck, verify, symcheck


def compile_flags(rec):
    """The recorded cl flags of a record without /GL and the LTCG link flags, so that plain
    and LTCG records built with the same flag set compare equal."""
    cl = rec.get('flags', '').split('|')[0]
    return ' '.join(t for t in cl.split() if t != '/GL') or '(none recorded)'


def print_flag_table(recs):
    """Info table: the recorded flag sets by address range, neighbouring records (in address
    order) with the same compile flags merged. Ranges whose set differs from the most common
    one are marked with *."""
    runs = []                                 # [first, last, n, n_obj, n_ltcg, flags]
    for addr in sorted(recs):
        rec, f = recs[addr], compile_flags(recs[addr])
        if not runs or runs[-1][5] != f:
            runs.append([addr, addr, 0, 0, 0, f])
        r = runs[-1]
        r[1] = addr
        r[2] += 1
        r[3 if rec.get('kind') == 'obj' else 4] += 1
    if not runs:
        return
    count = {}
    for r in runs:
        count[r[5]] = count.get(r[5], 0) + r[2]
    common = max(count, key=count.get)
    print('  info     flag sets by address range (records in address order, neighbours with the same')
    print('           compile flags merged; /GL and the LTCG link flags left out; * = not the most common set)')
    print('           %-19s %5s %5s %5s  %s' % ('range', 'recs', 'obj', 'ltcg', 'flags'))
    for first, last, n, n_obj, n_ltcg, f in runs:
        print('         %s %-19s %5d %5d %5d  %s' % ('*' if f != common else ' ', '%s-%s' % (first, last),
                                                    n, n_obj, n_ltcg, f))


def main():
    args = sys.argv[1:]
    if args and args[0] in ('-h', '--help'):
        print(__doc__); return 2
    unknown = [x for x in args if x != '--backfill-symbols']
    if unknown:
        print('Unknown argument(s): %s' % ' '.join(unknown)); return 2
    backfill = '--backfill-symbols' in args
    recorded_syms = {}
    for sr in symcheck.load():
        recorded_syms.setdefault(sr['function'], []).append(sr)
    to_backfill = []
    cfg = tslib.load_config()
    exe = tslib.original_exe(cfg)
    rows = status.load()
    recs = match.load_verified()
    problems, infos = [], []

    # 1. scan and rebuild every source file
    src_dir = os.path.join(tslib.ROOT, 'src')
    plain = sorted(os.path.join(src_dir, f) for f in os.listdir(src_dir) if f.endswith('.cpp'))
    built, scan = {}, {}
    for s in plain:
        rel = match.relsrc(s)
        ok, hints = match.scan_source(s, quiet=True)
        scan[rel] = (ok, hints)
        if not ok:
            problems.append(('-', rel, 'REJECTED by the guardrail scan (run verify.py on it to see why)'))
            continue
        r = subprocess.run('"%s" "%s"' % (os.path.join(tslib.HERE, 'build.bat'), s), shell=True,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        if r.returncode != 0:
            problems.append(('-', rel, 'BUILD FAILED'))
            continue
        built[rel] = os.path.join(cfg['paths']['build_dir'], os.path.splitext(os.path.basename(s))[0] + '.obj')
    ltcg_ok = False
    ltcg_dir = os.path.join(src_dir, 'ltcg')
    if os.path.isdir(ltcg_dir):
        import ltcgcheck
        for f in sorted(os.listdir(ltcg_dir)):
            if f.endswith('.cpp'):
                p = os.path.join(ltcg_dir, f)
                scan[match.relsrc(p)] = match.scan_source(p, quiet=True)
        if not ltcgcheck.scan_all_ltcg(quiet=True):
            problems.append(('-', 'src/ltcg', 'REJECTED by the guardrail scan'))
        elif not ltcgcheck.build():
            problems.append(('-', 'src/ltcg', 'LTCG BUILD FAILED'))
        else:
            ltcg_ok = True
            bdir = os.path.join(cfg['paths']['build_dir'], 'ltcg')
            orig_img = ltcgcheck.Image(cfg['paths']['exe'], original=True)
            ours = ltcgcheck.Image(os.path.join(bdir, 'ltcg.exe'))
            syms = ltcgcheck.read_map(os.path.join(bdir, 'ltcg.map'))

    # 2. every recorded source must be one this tool rebuilds
    outside = set()
    for addr in sorted(recs):
        if os.path.dirname(recs[addr]['source']) not in ('src', 'src/ltcg'):
            outside.add(addr)
            problems.append((addr, recs[addr]['source'],
                             'SOURCE NOT REBUILT: not directly in src/ or src/ltcg/'))

    # 3. re-check every matched / matched_hint / matched_asm function
    todo = [r for r in rows if r['status'] in match.MATCHED]
    n_ok = 0
    size_checked = set()                      # records size_rule (with the tail rule) has seen
    for r in todo:
        addr = r['address']
        rec = recs.get(addr)
        if rec is None:
            problems.append((addr, r['name'], 'NO RECORD in data\\verified.csv'))
            continue
        if addr in outside:
            continue                          # reported above
        src = os.path.join(tslib.ROOT, rec['source'])
        if not os.path.exists(src):
            problems.append((addr, rec['source'], 'SOURCE MISSING'))
            continue
        bad = False
        if match.sha256_file(src) != rec['source_sha256']:
            problems.append((addr, rec['source'], 'SOURCE CHANGED since verification'))
            bad = True
        # which @match line is this?
        ms = match.marks(src)
        idx = next((i for i, m in enumerate(ms) if m[1] == addr and m[3] == rec['symbol']), None)
        if idx is None:
            problems.append((addr, rec['source'], 'the @match line for %s is gone' % rec['symbol']))
            continue
        size = int(rec['size'])
        hints = scan.get(rec['source'], (True, {}))[1].get(idx, [])
        sz = match.size_rule(addr, size, rows, exe)
        size_checked.add(addr)
        if sz is None and ms[idx][2] != size:
            sz = 'SIZE MISMATCH: recorded size %d, @match line now says %d' % (size, ms[idx][2])
        if sz:
            problems.append((addr, rec['source'], sz))
            continue
        # the flags the file was just rebuilt with (config.ini, or its own // @flags line)
        if rec['kind'] == 'obj':
            have_build = rec['source'] in built
            now = match.flags_used(os.path.splitext(built[rec['source']])[0] + '.flags') if have_build else None
        else:
            have_build = ltcg_ok
            now = ltcgcheck.ltcg_flags(cfg, src) if ltcg_ok else None
        if have_build and now != ' '.join(rec.get('flags', '').split()):
            problems.append((addr, rec['source'], 'FLAGS CHANGED: recorded "%s", rebuilt with "%s"'
                             % (rec.get('flags', ''), now or '(no flags file)')))
            bad = True
        if rec['kind'] == 'obj':
            obj = built.get(rec['source'])
            if obj is None:
                continue                      # already reported (scan or build)
            st, nd = matchcheck.check(obj, rec['symbol'], int(addr, 16), size, exe, quiet=True)
            if st == 'size':
                ours, _ = verify.obj_function(obj, rec['symbol'])
                problems.append((addr, rec['source'], 'SIZE MISMATCH: compiled function is %d bytes, '
                                 'recorded size %d' % (len(ours), size)))
                continue
            if st != 'match':
                problems.append((addr, rec['source'], 'NO LONGER MATCHES (%s, %s bytes differ)' % (st, nd)))
                continue
            data, mask = verify.obj_function(obj, rec['symbol'])
            h = match.sha256_masked(data, mask)
            pairs = match.obj_symbol_pairs(obj, rec['symbol'], int(addr, 16), size, exe)
        else:
            if not ltcg_ok:
                continue
            res = ltcgcheck.compare(orig_img, ours, syms, rec['symbol'], int(addr, 16), size)
            if not res['ok'] and res['first'] and res['first'][1].startswith(('ours is longer', 'ours is shorter', 'our size')):
                problems.append((addr, rec['source'], 'SIZE MISMATCH (ltcg: %s)' % res['first'][1]))
                continue
            if not res['ok']:
                why = res['error'] or 'first difference at instruction %d' % res['first'][0]
                problems.append((addr, rec['source'], 'NO LONGER MATCHES (ltcg: %s)' % why))
                continue
            h = res['hash']
            pairs = ltcgcheck.symbol_pairs(orig_img, ours, syms, res, int(addr, 16))
        want = match.match_status(hints)
        if want != rec['status'] or r['status'] != rec['status']:
            problems.append((addr, rec['source'], 'HINT CHANGED: recorded %s, status %s, source now gives %s'
                             % (rec['status'], r['status'], want)))
            bad = True
        have = recorded_syms.get(addr)
        if not have:
            if backfill and not bad:
                to_backfill.append((addr, pairs))
            else:
                problems.append((addr, rec['source'], 'NO SYMBOL RECORD in data\\symbols.csv'
                                 ' (run reverify.py --backfill-symbols once)'))
                bad = True
        elif symcheck.as_set(have) != symcheck.as_set(symcheck.rows_for(addr, pairs)):
            problems.append((addr, rec['source'], 'SYMBOLS CHANGED since verification'))
            bad = True
        if h != rec['bytes_sha256']:
            infos.append((addr, rec['source'], 'bytes changed (still matches)'))
        if not bad:
            n_ok += 1

    # 3b. size rule 1 for records whose status is not matched (not re-checked above), and
    #     the cl of every record against the cl of the build that just rebuilt it
    in_todo = {r['address'] for r in todo}
    bdir_obj = cfg['paths']['build_dir']
    ltcg_cl = match.cl_version(os.path.join(bdir_obj, 'ltcg', 'ltcg.clver'))
    for addr in sorted(recs):
        rec = recs[addr]
        if addr not in in_todo:
            sz = match.size_rule(addr, int(rec['size']), rows, exe)
            if sz:
                problems.append((addr, rec['source'], sz))
        elif addr not in size_checked:        # matched, but skipped before size_rule above
            sz = match.tail_rule(addr, int(rec['size']), exe)
            if sz:
                problems.append((addr, rec['source'], sz))
        if rec['kind'] == 'ltcg':
            cur = ltcg_cl if ltcg_ok else None
        else:
            cur = None
            if rec['source'] in built:
                cur = match.cl_version(os.path.splitext(built[rec['source']])[0] + '.clver')
        if not rec.get('cl'):
            infos.append((addr, rec['source'], 'cl not recorded (current cl %s)' % (cur or '?')))
        elif cur and rec['cl'] != cur:
            infos.append((addr, rec['source'], 'recorded with cl %s, current cl %s' % (rec['cl'], cur)))

    # 4. symbol consistency over data/symbols.csv
    if to_backfill:
        for addr, pairs in to_backfill:
            symcheck.replace(addr, pairs)
        infos.append(('-', 'data/symbols.csv', 'backfilled symbols for %d function(s)' % len(to_backfill)))
    found, stale = symcheck.check_all()
    for t in found:
        problems.append(('-', 'data/symbols.csv', 'SYMBOL CONFLICT: ' + t))
    for a in stale:
        infos.append((a, 'data/symbols.csv', 'stale rows (no record in data/verified.csv; ignored)'))

    n_raw = sum(1 for r in recs.values() if r.get('raw') == 'yes')
    n_noraw = sum(1 for r in recs.values() if r.get('raw') not in ('yes', 'no'))
    infos.append(('-', 'data/verified.csv', '%d raw record(s) (raw=yes: raw-offset constructs)%s'
                  % (n_raw, '; %d record(s) predate the raw column' % n_noraw if n_noraw else '')))

    # progress: status matched (as in status.py summary) as a share of the Saber region
    saber = [r for r in rows if r['region'] == 'saber']
    s_bytes = sum(int(r['size']) for r in saber)
    m_rows = [r for r in saber if r['status'] == 'matched']
    m_bytes = sum(int(r['size']) for r in m_rows)
    infos.append(('-', 'data/status.csv', 'Saber region matched: %d of %d bytes (%.2f%%), %d of %d functions (%.2f%%)'
                  % (m_bytes, s_bytes, 100.0 * m_bytes / s_bytes if s_bytes else 0,
                     len(m_rows), len(saber), 100.0 * len(m_rows) / len(saber) if saber else 0)))

    print('Re-verified %d of %d matched/matched_hint/matched_asm functions.' % (n_ok, len(todo)))
    print_flag_table(recs)
    for a, s, m in infos:
        print('  info     %-9s %-24s %s' % (a, s, m))
    for a, s, m in problems:
        print('  PROBLEM  %-9s %-24s %s' % (a, s, m))
    if not problems:
        print('All good.')
    return 1 if problems else 0


if __name__ == '__main__':
    sys.exit(main())
