r"""Flag functions that show whole-program (LTCG) signs, without changing any status.

Usage:  python tools\ltcg_scan.py [--dry-run]

For each function in data\status.csv that has a file in decomp_dir, looks for:
  in_EAX, in_EDX, unaff_ESI, unaff_EDI, unaff_EBX   in Ghidra's decompile
  and esp,-8 / and esp,-16 (aligned frame)           in the disassembly
and writes the signs found, joined by '+', into the ltcg_suspect column
(empty when none). The status column is never touched.

Prints suspect counts by size bucket for the Saber region.
--dry-run   print the counts without writing data\status.csv
"""
import os, re, sys
from collections import Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib, status

DECOMP_SIGNS = ['in_EAX', 'in_EDX', 'unaff_ESI', 'unaff_EDI', 'unaff_EBX']
ALIGN = {
    'align8': re.compile(r'\bAND ESP,0xfffffff8\b'),
    'align16': re.compile(r'\bAND ESP,0xfffffff0\b'),
}
BUCKETS = [16, 32, 64, 128, 256, 512, 1024, 4096, 1 << 30]


def signs_for(text):
    dec, _, dis = text.partition('---- disassembly ----')
    found = [s for s in DECOMP_SIGNS if re.search(r'\b%s\b' % s, dec)]
    found += [k for k, rx in ALIGN.items() if rx.search(dis)]
    return found


def bucket(size):
    lo = 0
    for hi in BUCKETS:
        if size <= hi:
            return lo, hi
        lo = hi
    return lo, None


def main():
    a = sys.argv[1:]
    if a and a[0] in ('-h', '--help'):
        print(__doc__); return 2
    cfg = tslib.load_config()
    ddir = cfg['paths']['decomp_dir']
    rows = status.load()
    total, susp, per_sign = Counter(), Counter(), Counter()
    scanned = 0
    for r in rows:
        p = os.path.join(ddir, r['address'] + '.txt')
        if not os.path.exists(p):
            r.setdefault('ltcg_suspect', '')
            continue
        with open(p, errors='replace') as f:
            found = signs_for(f.read())
        r['ltcg_suspect'] = '+'.join(found)
        scanned += 1
        if r['region'] != 'saber':
            continue
        b = bucket(int(r['size']))
        total[b] += 1
        if found:
            susp[b] += 1
            for s in found:
                per_sign[s] += 1
    if '--dry-run' not in a:
        status.save(rows)
        print('Updated ltcg_suspect for %d functions in data\\status.csv' % scanned)

    print('\nSaber functions with whole-program signs, by size:')
    print('%-14s %7s %8s %6s' % ('size', 'total', 'suspect', 'share'))
    for b in sorted(total):
        lo, hi = b
        label = '%d-%d' % (lo + 1, hi) if hi and hi < (1 << 30) else '>%d' % lo
        print('%-14s %7d %8d %5.1f%%' % (label, total[b], susp[b], 100.0 * susp[b] / total[b]))
    t, s = sum(total.values()), sum(susp.values())
    print('%-14s %7d %8d %5.1f%%' % ('all', t, s, 100.0 * s / t if t else 0))
    print('\nBy sign (a function can have several):')
    for k, v in per_sign.most_common():
        print('  %-10s %6d' % (k, v))
    return 0


if __name__ == '__main__':
    sys.exit(main())
