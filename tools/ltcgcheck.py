r"""Compare functions in the linked LTCG pilot exe with the original, instruction by instruction.

Usage:
  python tools\ltcgcheck.py src\ltcg\FILE.cpp            check every @match line in the file
  python tools\ltcgcheck.py NAME_PART ADDRESS [--size N]  check one function
Options:
  --exe PATH   linked exe   (default: build_dir\ltcg\ltcg.exe, made by tools\ltcgbuild.bat)
  --map PATH   its map file (default: build_dir\ltcg\ltcg.map)
  -v           print both listings side by side

@match lines have the same form as for verify.py:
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
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib, status

try:
    import capstone
    from capstone import x86
except ImportError:
    sys.exit('capstone is needed: pip install capstone')

MAPLINE = re.compile(r'^\s*([0-9a-fA-F]{4}):([0-9a-fA-F]{8})\s+(\S+)\s+([0-9a-fA-F]{8})\s')


class Image:
    def __init__(self, path):
        self.exe = tslib.Exe(path)
        d = self.exe.data
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        self.base = self.exe.base
        self.size = struct.unpack_from('<I', d, pe + 24 + 56)[0]

    def is_addr(self, v):
        return self.base <= (v & 0xffffffff) < self.base + self.size


def read_map(path):
    syms = []
    with open(path, errors='replace') as f:
        for line in f:
            m = MAPLINE.match(line)
            if m and m.group(1) != '0000':
                syms.append((int(m.group(4), 16), m.group(3)))
    syms.sort()
    return syms


def find_symbol(syms, part):
    hits = [(va, n) for va, n in syms if part in n]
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
    nxt = [s for s, _ in syms if s > va]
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


def check(orig, ours, syms, part, addr, size, verbose=False):
    sym, amb = find_symbol(syms, part)
    if sym is None:
        if amb:
            print('%s: %d symbols match %r:' % (addr, len(amb), part))
            for va, n in amb[:10]:
                print('    %08x %s' % (va, n))
        else:
            print('%08x  %-40s NOT IN MAP (inlined or removed by the linker?)' % (addr, part))
        return False
    va, name, nxt = sym
    our_size = trim_padding(ours, va, nxt)
    span = max(size, our_size or 0) + 16
    a = decode(orig, addr, size)
    b = decode(ours, va, span)
    a_end, b_end = addr + size, va + (our_size or size)
    ok = True
    first = None
    for k, ia in enumerate(a):
        if k >= len(b):
            first = (k, ia, None, 'ours is shorter')
            break
        ib = b[k]
        if not same(orig, ia, addr, a_end, ours, ib, va, b_end):
            first = (k, ia, ib, 'differs')
            break
    if first is None and our_size is not None and our_size != size:
        first = (len(a), None, b[len(a)] if len(a) < len(b) else None,
                 'ours is longer (%d bytes vs %d)' % (our_size, size))
    ok = first is None
    tag = 'MATCH' if ok else 'DIFFERS'
    print('%08x  %-40s %-8s ours at %08x, %s bytes vs original %d' %
          (addr, name[:40], tag, va, our_size if our_size is not None else '?', size))
    if not ok:
        k, ia, ib, why = first
        print('    first difference at instruction %d (%s):' % (k, why))
        print('      original +%04x  %s' % (ia.address - addr, fmt(ia)) if ia else '      original  (end)')
        print('      ours     +%04x  %s' % (ib.address - va, fmt(ib)) if ib else '      ours      (end)')
    if verbose:
        print('    %-58s | %s' % ('original', 'ours'))
        for k in range(max(len(a), len([i for i in b if i.address < b_end]))):
            l = fmt(a[k]) if k < len(a) else ''
            r = fmt(b[k]) if k < len(b) and b[k].address < b_end else ''
            print('    %-58s | %s' % (l[:58], r))
    return ok


def main():
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'):
        print(__doc__); return 2
    cfg = tslib.load_config()
    bdir = os.path.join(cfg['paths']['build_dir'], 'ltcg')
    exe = a[a.index('--exe') + 1] if '--exe' in a else os.path.join(bdir, 'ltcg.exe')
    mp = a[a.index('--map') + 1] if '--map' in a else os.path.join(bdir, 'ltcg.map')
    verbose = '-v' in a
    orig = tslib.Exe(cfg['paths']['exe'])
    orig_img = Image(cfg['paths']['exe'])
    ours = Image(exe)
    syms = read_map(mp)
    jobs = []
    if a[0].lower().endswith('.cpp'):
        marks = re.findall(r'@match\s+([0-9a-fA-F]+)\s+(\d+)\s+(\S+)', open(a[0]).read())
        jobs = [(int(ad, 16), int(sz), part) for ad, sz, part in marks]
    else:
        part, addr = a[0], int(a[1], 16)
        if '--size' in a:
            size = int(a[a.index('--size') + 1])
        else:
            row = [r for r in status.load() if r['address'] == '%08x' % addr]
            if not row:
                sys.exit('give --size, %08x is not in data\\status.csv' % addr)
            size = int(row[0]['size'])
        jobs = [(addr, size, part)]
    n_ok = sum(check(orig_img, ours, syms, part, addr, size, verbose) for addr, size, part in jobs)
    print('\n%d of %d match (address operands masked).' % (n_ok, len(jobs)))
    return 0 if n_ok == len(jobs) else 1


if __name__ == '__main__':
    sys.exit(main())
