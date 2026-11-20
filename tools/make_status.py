r"""One-off: builds data\status.csv from the Ghidra export + library match list.
Usage: python tools\make_status.py ghidra_functions.csv library_functions.csv
Region boundaries are ESTIMATES from the project doc; fix them as you learn more."""
import csv, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib, status

REGIONS = [  # (start, end, region, default status)
    (0x401000, 0x9bd000, 'saber', 'unstarted'),
    (0x9bd000, 0x9cb000, 'gap', 'unstarted'),
    (0x9cb000, 0xa5d000, 'fmod_est', 'middleware'),
    (0xa5d000, 0xa91000, 'runtime', 'unstarted'),
    (0xa91000, 0xb07000, 'unknown', 'unstarted'),
    (0xb07000, 0x10fa000, 'havok_est', 'middleware'),
    (0x10fa000, 0x10fc000, 'patch', 'patched'),
]


def main():
    ghidra, libs = sys.argv[1:3]
    lib = {}
    with open(libs, newline='') as f:
        for r in csv.DictReader(f):
            if r['status'] == 'exact':
                lib.setdefault(int(r['address'], 16), r['name'])
    rows = []
    with open(ghidra, newline='') as f:
        for r in csv.DictReader(f):
            va = int(r['Location'], 16)
            region, st = 'other', 'unstarted'
            for lo, hi, rg, ds in REGIONS:
                if lo <= va < hi:
                    region, st = rg, ds
            name, note = '', ''
            if va in lib:
                st, name = 'library', lib[va]
            if va == 0x4a5190:
                st, note = 'patched', 'jumps into the HATRED patch at 0x4a5196'
            rows.append(dict(address='%08x' % va, size=r['Function Size'], ghidra_name=r['Name'],
                             region=region, status=st, name=name, notes=note))
    rows.sort(key=lambda r: r['address'])
    status.save(rows)
    print('wrote', len(rows), 'rows to', status.PATH)


if __name__ == '__main__':
    main()
