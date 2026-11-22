r"""Build a caller-to-callee map from the Ghidra disassembly in decomp_dir.

Usage:  python tools\callgraph.py [--out PATH]

Reads every <ADDR>.txt in decomp_dir (config.ini) and collects CALL and JMP
instructions with absolute targets (`CALL 0x00401234`, `JMP 0x00401234`).
Indirect calls/jumps through registers or memory are ignored.

A JMP counts as an edge only when its target is a known function start
(data\timeshift_functions.csv) outside the caller's own address range, so
ordinary branches inside a function are left out. Tail calls are kept.

Writes C:\timeshift-work\callgraph.csv by default (outside the repo; it is
derived from the game, do not commit it) with columns:
    callee, caller_count, callers   (callers separated by spaces, sorted)
"""
import csv, os, re, sys
from collections import defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib

DEFAULT_OUT = r'C:\timeshift-work\callgraph.csv'
LINE = re.compile(r'^([0-9a-f]{8})\s+(?:[0-9a-f]{2} )+\s*(CALL|JMP)\s+0x([0-9a-f]+)\s*$')


def load_functions():
    """Return {address int: size int} for every function Ghidra knows."""
    funcs = {}
    with open(os.path.join(tslib.ROOT, 'data', 'timeshift_functions.csv'), newline='') as f:
        for r in csv.DictReader(f):
            try:
                funcs[int(r['Location'], 16)] = int(r['Function Size'])
            except ValueError:
                pass
    return funcs


def build(decomp_dir, funcs):
    edges = defaultdict(set)          # callee -> set of callers
    for name in os.listdir(decomp_dir):
        if not name.endswith('.txt'):
            continue
        try:
            caller = int(name[:-4], 16)
        except ValueError:
            continue
        size = funcs.get(caller, 0)
        with open(os.path.join(decomp_dir, name), errors='replace') as f:
            text = f.read()
        _, _, dis = text.partition('---- disassembly ----')
        for line in dis.splitlines():
            m = LINE.match(line.strip())
            if not m:
                continue
            target = int(m.group(3), 16)
            if m.group(2) == 'JMP':
                if target not in funcs or caller <= target < caller + max(size, 1):
                    continue
            edges[target].add(caller)
    return edges


def main():
    a = sys.argv[1:]
    if a and a[0] in ('-h', '--help'):
        print(__doc__); return 2
    out = a[a.index('--out') + 1] if '--out' in a else DEFAULT_OUT
    cfg = tslib.load_config()
    funcs = load_functions()
    edges = build(cfg['paths']['decomp_dir'], funcs)
    with open(out, 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['callee', 'caller_count', 'callers'])
        for callee in sorted(edges):
            callers = sorted(edges[callee])
            w.writerow(['%08x' % callee, len(callers), ' '.join('%08x' % c for c in callers)])
    n_edges = sum(len(v) for v in edges.values())
    print('Wrote %s: %d callees, %d caller->callee edges' % (out, len(edges), n_edges))
    return 0


if __name__ == '__main__':
    sys.exit(main())
