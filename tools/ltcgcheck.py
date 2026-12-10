r"""Compare functions in the linked LTCG pilot exe with the original, instruction by instruction.

Usage:
  python tools\ltcgcheck.py src\ltcg\FILE.cpp            rebuild (tools\ltcgbuild.bat), then check
                                                         every @match line in the file
  python tools\ltcgcheck.py NAME_PART ADDRESS [--size N]  check one function
Options:
  --exe PATH   linked exe   (default: build_dir\ltcg\ltcg.exe, made by tools\ltcgbuild.bat);
               with --exe, file mode does not rebuild
  --map PATH   its map file (default: build_dir\ltcg\ltcg.map)
  -v           print both listings side by side
  --brief      only the result lines, and for each mismatch the first differing
               instruction with 3 instructions of context
  --record     rebuild with tools\ltcgbuild.bat, then for every match write
               data\verified.csv (with the file's exact flags, the cl version and
               raw = yes/no, see tools\match.py) and data\symbols.csv
               and set the status (matched, or matched_asm / matched_hint when tagged);
               a match whose symbols conflict with data\symbols.csv (see
               tools\symcheck.py) is refused
Size rules (both modes; breaking one is a failed attempt, never recorded):
  1. SIZE (the @match size, or --size, or the status size) must equal the size in
     data\status.csv, or be smaller when the original bytes from ADDRESS+SIZE to
     ADDRESS+status size are all int3/nop padding (at most 15 bytes).
  2. Our linked function, without trailing int3/nop padding, must be exactly SIZE bytes.
  3. Tail rule: the original range must end with ret / ret imm16 / jmp / int3, or a call
     followed by padding (also when it ends exactly on a 16-byte boundary). A range may also
     end with a switch jump table after its last ret/jmp (tools\match.py jump_table): an npad
     filler, then 4-byte absolute entries that all point at instruction starts inside the
     function; SIZE counts the table, the padding check applies after it, and our table must
     point at the same offsets.
Failed checks count as attempts in both modes (file and NAME ADDRESS, also with --exe/--map),
but only when the function's own source segment (its @match line to the next @match line,
CRLF normalised; in NAME ADDRESS mode the segment for ADDRESS in src\ltcg\*.cpp and the
nogl.txt files) differs from the one at its last counted attempt (hash in data\attempts.csv).

Only map symbols with the f (function) flag are matched against NAME_PART; data symbols
are still used to name address operands for data\symbols.csv.

Guardrails (tools\match.py): every src\ltcg\*.cpp and every file listed in src\ltcg\nogl.txt
(compiled without /GL, see tools\ltcgbuild.bat) is scanned for forbidden constructs without
a tag; failed checks count as attempts (cap 6, then near).

@match lines have the same form as for verify.py (the line starts, after whitespace, with
// @match; a @match token anywhere else is ignored):
    // @match ADDRESS SIZE NAME_PART [FriendlyName]
NAME_PART is a piece of the decorated name as it appears in the map file.

A linked exe has no relocation records, so both sides are decoded with capstone and
address-like operands are masked:
  - call/jmp/jcc targets: compared as offsets from the function start when both
    targets are inside their own function, ignored when both are outside
  - 32-bit memory displacements and 32-bit immediates that differ and are inside
    the image on BOTH sides (absolute addresses); otherwise the raw values must agree
Everything else (opcodes, registers, struct offsets, constants, lengths) must be equal.
Needs:  pip install capstone
"""
import hashlib, os, re, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bisect
import tslib, status, match, symcheck

try:
    import capstone
    from capstone import x86
except ImportError:
    sys.exit('capstone is needed: pip install capstone')

# section:offset  name  Rva+Base  [f [i]]  object ; the f flag marks a function symbol
MAPLINE = re.compile(r'^\s*([0-9a-fA-F]{4}):([0-9a-fA-F]{8})\s+(\S+)\s+([0-9a-fA-F]{8})\s+(f\s)?')


class Image:
    def __init__(self, path, original=False):
        self.exe = tslib.original_exe() if original else tslib.Exe(path)
        d = self.exe.data
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        self.base = self.exe.base
        self.size = struct.unpack_from('<I', d, pe + 24 + 56)[0]

    def is_addr(self, v):
        return self.base <= (v & 0xffffffff) < self.base + self.size


def read_map(path):
    """[(address, name, is_function)] for every map symbol, sorted."""
    syms = []
    with open(path, errors='replace') as f:
        for line in f:
            m = MAPLINE.match(line + ' ')
            if m and m.group(1) != '0000':
                syms.append((int(m.group(4), 16), m.group(3), bool(m.group(5))))
    syms.sort()
    return syms


def find_symbol(syms, part):
    """The one function symbol (f flag) whose name contains part; data symbols never count."""
    hits = [(va, n) for va, n, func in syms if func and part in n]
    exact = [h for h in hits if h[1] == part]
    if exact:
        hits = exact
    # the same symbol can appear in Publics and Static lists; collapse by address
    by_va = {}
    for va, n in hits:
        by_va.setdefault(va, n)
    if len(by_va) != 1:
        return None, sorted(by_va.items())
    va, n = next(iter(by_va.items()))
    nxt = [s for s, _, _ in syms if s > va]
    return (va, n, nxt[0] if nxt else None), None


def decode(img, va, size):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    return list(md.disasm(img.exe.read(va, size), va))


def is_rel_branch(i):
    return (i.group(capstone.CS_GRP_JUMP) or i.group(capstone.CS_GRP_CALL)) and \
        len(i.operands) == 1 and i.operands[0].type == x86.X86_OP_IMM


def fields(i):
    """32-bit displacement / immediate fields of a non-branch instruction: [(offset, value)]."""
    out = []
    raw = bytes(i.bytes)
    if i.disp_size == 4:
        out.append((i.disp_offset, struct.unpack_from('<I', raw, i.disp_offset)[0]))
    if i.imm_size == 4:
        out.append((i.imm_offset, struct.unpack_from('<I', raw, i.imm_offset)[0]))
    return out


def same(orig, ia, a_start, a_end, ours, ib, b_start, b_end):
    """True when two instructions are equal once address-like operands are masked.
    A field is masked only when it looks like an address in BOTH images; otherwise its
    raw value must be equal (so constants such as 0x1000000 are still compared)."""
    if ia.mnemonic != ib.mnemonic or len(ia.bytes) != len(ib.bytes):
        return False
    ba, bb = bytearray(ia.bytes), bytearray(ib.bytes)
    if is_rel_branch(ia) and is_rel_branch(ib):
        ta, tb = ia.operands[0].imm, ib.operands[0].imm
        ina, inb = a_start <= ta < a_end, b_start <= tb < b_end
        if ina != inb or (ina and ta - a_start != tb - b_start):
            return False
        for b, i in ((ba, ia), (bb, ib)):
            b[i.imm_offset:i.imm_offset + i.imm_size] = bytes(i.imm_size)
        return ba == bb
    fa, fb = fields(ia), fields(ib)
    if [o for o, _ in fa] != [o for o, _ in fb]:
        return False
    for (off, va), (_, vb) in zip(fa, fb):
        if va != vb and orig.is_addr(va) and ours.is_addr(vb):
            ba[off:off + 4] = bytes(4)
            bb[off:off + 4] = bytes(4)
    return ba == bb


def trim_padding(img, va, end):
    """Our function ends at the next map symbol; drop int3/nop padding before it."""
    if end is None:
        return None
    d = img.exe.read(va, end - va)
    n = len(d)
    while n > 0 and d[n - 1] in (0xcc, 0x90):
        n -= 1
    return n


def fmt(i):
    return '%-24s %s %s' % (i.bytes.hex(' '), i.mnemonic, i.op_str)


def masked_hash(img, insns, start, end):
    """SHA-256 of our function bytes with address-like fields zeroed (layout-independent)."""
    out = bytearray()
    for i in insns:
        if i.address >= end:
            break
        b = bytearray(i.bytes)
        if is_rel_branch(i):
            t = i.operands[0].imm
            if not (start <= t < end):
                b[i.imm_offset:i.imm_offset + i.imm_size] = bytes(i.imm_size)
        else:
            for off, v in fields(i):
                if img.is_addr(v):
                    b[off:off + 4] = bytes(4)
        out += b
    return hashlib.sha256(bytes(out)).hexdigest()


def compare(orig, ours, syms, part, addr, size):
    """Compare one function. Returns a dict: ok, error, name, va, our_size, a, b, first, hash."""
    sym, amb = find_symbol(syms, part)
    if sym is None:
        if amb:
            return dict(ok=False, error='%d symbols match %r: %s' % (
                len(amb), part, ', '.join('%08x %s' % x for x in amb[:5])), name=part)
        return dict(ok=False, error='NOT IN MAP (inlined or removed by the linker?)', name=part)
    va, name, nxt = sym
    # the last symbol of a section (or of the whole map) ends at the section's end, not at
    # the next symbol of another section (or nowhere)
    sec_end = ours.exe.section_end(va)
    if sec_end is not None and (nxt is None or nxt > sec_end):
        nxt = sec_end
    our_size = trim_padding(ours, va, nxt)
    span = max(size, our_size or 0) + 16
    # a switch jump table ending the original range: compare instructions up to it, then the
    # table by entry offsets (match.jump_table / table_entries_check)
    table, why = match.jump_table(addr, size, orig.exe)
    if why:
        return dict(ok=False, error='SIZE MISMATCH: %08x+%d: %s' % (addr, size, why), name=name, first=None)
    code = table['code_end'] - addr if table else size
    a = decode(orig, addr, code)
    b = decode(ours, va, span)
    a_end, b_end = addr + size, va + (our_size or size)
    if table:
        b = [i for i in b if i.address < va + code]
    first = None
    for k, ia in enumerate(a):
        if k >= len(b):
            first = (k, 'ours is shorter')
            break
        if not same(orig, ia, addr, a_end, ours, b[k], va, b_end):
            first = (k, 'differs')
            break
    # size rule 2: our function, without trailing int3/nop padding, is exactly SIZE bytes
    if first is None and our_size is None:
        first = (len(a), 'our size is unknown (no symbol or section end after it)')
    elif first is None and our_size != size:
        first = (len(a), 'ours is %s (%d bytes vs %d)' % ('longer' if our_size > size else 'shorter', our_size, size))
    extra = b''
    if table:
        t = table['table'] - addr
        n = (size - t) // 4
        raw = ours.exe.read(va + t, 4 * n)
        offs = [(e - va) & 0xffffffff for e in struct.unpack('<%dI' % n, raw)] if len(raw) == 4 * n else []
        if first is None:
            if b and b[-1].address + b[-1].size != va + code:
                first = (len(a), 'ours does not end an instruction where the jump table starts')
            else:
                bad = match.table_entries_check(table, addr, offs, ours.exe.read(va + code, t - code))
                if bad:
                    first = (len(a), bad)
        extra = ('|table:' + ','.join('%x' % o for o in offs)).encode()
        h = hashlib.sha256((masked_hash(ours, b, va, va + code)).encode() + extra).hexdigest()
    else:
        h = masked_hash(ours, b, va, b_end)
    return dict(ok=first is None, error=None, name=name, va=va, our_size=our_size, a=a,
                b=[i for i in b if i.address < b_end], first=first, end=b_end, hash=h)


class MapIndex:
    """Map-file symbols by address, for naming the targets of address operands."""

    def __init__(self, syms):
        self.vas, self.names = [], []
        for va, n, _ in syms:
            if tslib.anonymous_symbol(n):
                continue
            if self.vas and self.vas[-1] == va:
                continue                      # first non-anonymous name at an address wins
            self.vas.append(va)
            self.names.append(n)
        self.all_vas = sorted({va for va, _, _ in syms})

    def exact(self, va):
        k = bisect.bisect_left(self.vas, va)
        return self.names[k] if k < len(self.vas) and self.vas[k] == va else None

    def containing(self, img, va):
        """(symbol va, name) of the named symbol holding va: the nearest map symbol at or
        below va must be named and in the same section as va."""
        k = bisect.bisect_right(self.all_vas, va) - 1
        if k < 0:
            return None
        sva = self.all_vas[k]
        name = self.exact(sva)
        end = img.exe.section_end(sva)
        if name is None or end is None or va >= end:
            return None
        return sva, name


def symbol_pairs(orig, ours, syms, r, addr):
    """[(symbol, original address, kind)] for a matched LTCG function: its own symbol, the
    targets of calls/jumps leaving it, and address operands, named from our map file and
    paired with the value in the same field of the original instruction."""
    idx = r.get('index') or MapIndex(syms)
    start, end = r['va'], r['end']
    pairs = [] if tslib.anonymous_symbol(r['name']) else [(r['name'], addr, 'self')]
    for ia, ib in zip(r['a'], r['b']):
        if is_rel_branch(ia) and is_rel_branch(ib):
            tb, ta = ib.operands[0].imm, ia.operands[0].imm
            if start <= tb < end:
                continue
            name = idx.exact(tb)
            if name:
                pairs.append((name, ta & 0xffffffff, 'branch'))
            continue
        for (off, va), (_, vb) in zip(fields(ia), fields(ib)):
            if not (orig.is_addr(va) and ours.is_addr(vb)):
                continue
            hit = idx.containing(ours, vb)
            if hit is None or hit[0] == start:
                continue
            sva, name = hit
            pairs.append((name, (va - (vb - sva)) & 0xffffffff, 'data'))
    return pairs


def report(r, addr, size, verbose=False, brief=False):
    if r['error']:
        print('%08x  %-40s %s' % (addr, r['name'][:40], r['error']))
        return
    tag = 'MATCH' if r['ok'] else 'DIFFERS'
    print('%08x  %-40s %-8s ours at %08x, %s bytes vs original %d' %
          (addr, r['name'][:40], tag, r['va'], r['our_size'] if r['our_size'] is not None else '?', size))
    a, b = r['a'], r['b']
    if not r['ok']:
        k, why = r['first']
        if brief:
            print('    first difference at instruction %d (%s)   (original | ours)' % (k, why))
            for l in match.context_diff(a, b, k, 3, a_base=addr):
                print(l)
        else:
            ia = a[k] if k < len(a) else None
            ib = b[k] if k < len(b) else None
            print('    first difference at instruction %d (%s):' % (k, why))
            print('      original +%04x  %s' % (ia.address - addr, fmt(ia)) if ia else '      original  (end)')
            print('      ours     +%04x  %s' % (ib.address - r['va'], fmt(ib)) if ib else '      ours      (end)')
    if verbose and not brief:
        print('    %-58s | %s' % ('original', 'ours'))
        for k in range(max(len(a), len(b))):
            l = fmt(a[k]) if k < len(a) else ''
            rr = fmt(b[k]) if k < len(b) else ''
            print('    %-58s | %s' % (l[:58], rr))


LINK_FLAGS = ' | link /LTCG /OPT:NOREF /OPT:NOICF'


def ltcg_flags(cfg, src):
    """The exact flags the last tools\\ltcgbuild.bat compiled src with (from the NAME.flags
    file it writes per object; nogl_NAME.flags for a file listed in nogl.txt), plus the
    link flags; None when the build left no flags file for src."""
    bdir = os.path.join(cfg['paths']['build_dir'], 'ltcg')
    name = os.path.splitext(os.path.basename(src))[0]
    nogl = os.path.normcase(os.path.abspath(src)) in {os.path.normcase(p) for p in nogl_sources()}
    f = match.flags_used(os.path.join(bdir, ('nogl_' if nogl else '') + name + '.flags'))
    return f + LINK_FLAGS if f else None


NOGL_LIST = os.path.join(tslib.ROOT, 'src', 'ltcg', 'nogl.txt')


def nogl_sources():
    """Files linked into the LTCG build but compiled without /GL: the paths listed in
    src\\ltcg\\nogl.txt (relative to src\\ltcg, # comments). tools\\ltcgbuild.bat reads the
    same list; this is the only place such files are named."""
    if not os.path.exists(NOGL_LIST):
        return []
    out = []
    with open(NOGL_LIST) as f:
        for line in f:
            line = line.strip()
            if line and not line.startswith('#'):
                out.append(os.path.normpath(os.path.join(os.path.dirname(NOGL_LIST), line)))
    return out


def scan_all_ltcg(quiet=False):
    """Every file in src\\ltcg (and every nogl.txt file) goes into the same link, so all
    must pass the scan."""
    d = os.path.join(tslib.ROOT, 'src', 'ltcg')
    ok = True
    files = [os.path.join(d, f) for f in sorted(os.listdir(d)) if f.endswith('.cpp')]
    for p in files + nogl_sources():
        if not os.path.isfile(p):
            if not quiet:
                print('src\\ltcg\\nogl.txt lists a missing file: %s' % p)
            ok = False
            continue
        good, _ = match.scan_source(p, quiet=quiet)
        ok = ok and good
    return ok


def build():
    r = subprocess.run('"%s"' % os.path.join(tslib.HERE, 'ltcgbuild.bat'), shell=True,
                       stdout=subprocess.DEVNULL)
    return r.returncode == 0


def main():
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'):
        print(__doc__); return 2
    rec, brief, verbose = '--record' in a, '--brief' in a, '-v' in a
    cfg = tslib.load_config()
    if rec and ('--exe' in a or '--map' in a):
        print('--record cannot be used with --exe/--map: a match is recorded only from a fresh build.')
        return 2
    if not scan_all_ltcg():
        return 3
    file_mode = a[0].lower().endswith('.cpp')
    # file mode always compares a fresh build, unless an exe is named with --exe
    if (rec or (file_mode and '--exe' not in a)) and not build():
        print('tools\\ltcgbuild.bat failed; run it to see the messages.')
        return 1
    bdir = os.path.join(cfg['paths']['build_dir'], 'ltcg')
    exe = a[a.index('--exe') + 1] if '--exe' in a else os.path.join(bdir, 'ltcg.exe')
    mp = a[a.index('--map') + 1] if '--map' in a else os.path.join(bdir, 'ltcg.map')
    clv = match.cl_version(os.path.join(bdir, 'ltcg.clver'))
    if rec and not clv:
        print('The LTCG build left no compiler banner (%s); cannot record the cl version.'
              % os.path.join(bdir, 'ltcg.clver'))
        return 1
    orig_img = Image(cfg['paths']['exe'], original=True)
    ours = Image(exe)
    syms = read_map(mp)
    src, hints, raws, flags = None, {}, {}, None
    if file_mode:
        src = a[0]
        _, hints = match.scan_source(src, quiet=True)
        raws = match.raw_counts(src)
        flags = ltcg_flags(cfg, src)
        if rec and not flags:
            print('The LTCG build left no flags file for %s; cannot record the flags.' % src)
            return 1
        jobs = [(int(ad, 16), sz, part, fr) for _, ad, sz, part, fr in match.marks(src)]
    else:
        if rec:
            print('--record needs a source file: python tools\\ltcgcheck.py src\\ltcg\\FILE.cpp --record')
            return 2
        part, addr = a[0], int(a[1], 16)
        if '--size' in a:
            size = int(a[a.index('--size') + 1])
        else:
            row = [r for r in status.load() if r['address'] == '%08x' % addr]
            if not row:
                sys.exit('give --size, %08x is not in data\\status.csv' % addr)
            size = int(row[0]['size'])
        jobs = [(addr, size, part, '')]
    rows = status.load()
    n_ok = n_hint = n_rec = 0
    failed, matched, refused = {}, set(), []
    index = MapIndex(syms)
    for idx, (addr, size, part, friendly) in enumerate(jobs):
        key = '%08x' % addr
        r = compare(orig_img, ours, syms, part, addr, size)
        bad_size = match.size_rule(key, size, rows, orig_img.exe)
        if bad_size:                            # size rule 1: a failed attempt, never recorded
            r['ok'] = False
            r['error'] = bad_size
        report(r, addr, size, verbose, brief)
        h = hints.get(idx, [])
        if r['ok']:
            n_ok += 1
            matched.add(key)
            if h:
                n_hint += 1
                print('    (tagged: %s -> %s)' % ('; '.join(h), match.match_status(h)))
            if rec:
                r['index'] = index
                pairs = symbol_pairs(orig_img, ours, syms, r, addr)
                clash = symcheck.conflicts_for(key, pairs)
                if clash:
                    refused.append((key, part, clash))
                    continue
                stt = match.match_status(h)
                match.record(key, stt, 'ltcg', src, part, size, r['hash'], flags, h, clv, raws.get(idx, 0))
                if raws.get(idx):
                    print('    raw-offset constructs: %d (recorded raw=yes)' % raws[idx])
                symcheck.replace(key, pairs)
                match.apply_result(rows, key, stt, friendly or part)
                n_rec += 1
        else:
            failed.setdefault(key, r['error'] or 'ltcg: first difference at instruction %d' % r['first'][0])
    # file mode and single-function mode alike; counted only when the function's own source
    # segment changed since its last counted attempt (single-function mode: the segment for
    # that address in src\ltcg\*.cpp and the nogl.txt files)
    capped, unchanged = [], []
    if file_mode:
        segs = match.segment_hashes(src)
        seg_of = lambda key: segs.get(key, match.NO_SEGMENT)
    else:
        d = os.path.join(tslib.ROOT, 'src', 'ltcg')
        paths = [os.path.join(d, f) for f in sorted(os.listdir(d)) if f.endswith('.cpp')] + nogl_sources()
        seg_of = lambda key: match.segment_hash_for(key, paths)
    for key, res in failed.items():
        if key in matched:
            continue
        n, counted = match.bump_attempt(rows, key, res, seg_of(key))
        if not counted:
            if n:
                unchanged.append(key)
        elif n >= match.ATTEMPT_CAP:
            capped.append(key)
    status.save(rows)
    if unchanged:
        print('\nNot counted as attempts (source segment unchanged since the last counted attempt): %s'
              % ', '.join(unchanged))
    for key in capped:
        print('\nATTEMPT CAP: %s reached %d failed attempts; status set to near. Move on.' % (key, match.ATTEMPT_CAP))
    for key, part, clash in refused:
        print('\nREFUSED to record %s %s: it matches, but its symbols conflict with data\\symbols.csv:' % (key, part))
        for t in clash:
            print('  ' + t)
        print('  Use one name per original address (and one address per name), then record again.')
    if rec:
        print('\nRecorded %d match(es) in data\\verified.csv, data\\symbols.csv and data\\status.csv%s' %
              (n_rec, ' (%d tagged: matched_asm / matched_hint)' % n_hint if n_hint else ''))
    print('\n%d of %d match (address operands masked).' % (n_ok, len(jobs)))
    return 0 if n_ok == len(jobs) and not refused else 1


if __name__ == '__main__':
    sys.exit(main())
