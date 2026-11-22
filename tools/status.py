r"""Track progress per function in data\status.csv.

  python tools\status.py summary                 counts by status and region
  python tools\status.py next [N] [MAXSIZE] [MINSIZE]   N smallest unstarted Saber functions (default 15, size 12 to 128)
  python tools\status.py set ADDRESS STATUS [NAME] [NOTE]   record a result
  python tools\status.py show ADDRESS            show one row

Statuses: unstarted, identified, attempted, near, matched, matched_hint, library, middleware, patched, ltcg
(ltcg = built with whole-program optimisation; passes values in unusual registers; set aside for later)
(matched_hint = matches, but only with a tagged construct: // ASM_ALLOWED: or // HINT:)

'set ADDRESS matched' and 'set ADDRESS matched_hint' are refused unless data\verified.csv
holds a record for that address (written only by verify.py / ltcgcheck.py --record) whose
source file still has the recorded SHA-256. matched_hint is never upgraded to matched here.
"""
import csv, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib

PATH = os.path.join(tslib.ROOT, 'data', 'status.csv')
STATUSES = ['unstarted', 'identified', 'attempted', 'near', 'matched', 'matched_hint', 'library', 'middleware', 'patched', 'ltcg']
FIELDS = ['address', 'size', 'ghidra_name', 'region', 'status', 'name', 'notes', 'ltcg_suspect']
# ltcg_suspect is filled by tools\ltcg_scan.py: whole-program signs found, joined by '+', or empty.


def load():
    with open(PATH, newline='') as f:
        return list(csv.DictReader(f))


def save(rows):
    with open(PATH, 'w', newline='') as f:
        w = csv.DictWriter(f, FIELDS, restval='')
        w.writeheader()
        w.writerows(rows)


def verified_check(addr, wanted):
    r"""Return an error string, or None when data\verified.csv backs this status."""
    import match
    rec = match.load_verified().get(addr)
    if rec is None:
        return (r'no record for %s in data\verified.csv. Run python tools\verify.py SOURCE --record '
                r'(or tools\ltcgcheck.py SOURCE --record); they set the status themselves.' % addr)
    if wanted == 'matched' and rec['status'] != 'matched':
        return '%s is recorded as %s; it cannot be set to plain matched.' % (addr, rec['status'])
    src = os.path.join(tslib.ROOT, rec['source'])
    if not os.path.exists(src):
        return 'the recorded source %s no longer exists.' % rec['source']
    if match.sha256_file(src) != rec['source_sha256']:
        return '%s changed since %s was verified; verify it again.' % (rec['source'], addr)
    return None


def main():
    a = sys.argv[1:]
    if not a:
        print(__doc__); return 2
    rows = load()
    if a[0] == 'summary':
        from collections import Counter
        c = Counter(r['status'] for r in rows)
        total_saber = [r for r in rows if r['region'] == 'saber']
        for s in STATUSES:
            print('%-11s %6d' % (s, c.get(s, 0)))
        m = sum(1 for r in total_saber if r['status'] == 'matched')
        mb = sum(int(r['size']) for r in total_saber if r['status'] == 'matched')
        mh = sum(1 for r in total_saber if r['status'] == 'matched_hint')
        tb = sum(int(r['size']) for r in total_saber)
        print('\nSaber code matched: %d of %d functions, %d of %d bytes (%.1f%%)' %
              (m, len(total_saber), mb, tb, 100.0 * mb / tb if tb else 0))
        if mh:
            print('Plus %d matched_hint (tagged; not counted above)' % mh)
    elif a[0] == 'next':
        n = int(a[1]) if len(a) > 1 else 15
        mx = int(a[2]) if len(a) > 2 else 128
        mn = int(a[3]) if len(a) > 3 else 12
        cand = [r for r in rows if r['region'] == 'saber' and r['status'] == 'unstarted' and int(r['size']) <= mx]
        cand = [r for r in cand if int(r['size']) >= mn]
        cand.sort(key=lambda r: int(r['size']))
        for r in cand[:n]:
            print('%s  %4s bytes  %s' % (r['address'], r['size'], r['ghidra_name']))
    elif a[0] == 'set' and len(a) >= 3:
        if a[2] not in STATUSES:
            print('Unknown status. Use one of:', ', '.join(STATUSES)); return 2
        addr = a[1].lower().zfill(8)
        if a[2] in ('matched', 'matched_hint'):
            err = verified_check(addr, a[2])
            if err:
                print('REFUSED:', err); return 1
        for r in rows:
            if r['address'] == addr:
                r['status'] = a[2]
                if len(a) > 3 and a[3]: r['name'] = a[3]
                if len(a) > 4: r['notes'] = a[4]
                save(rows)
                print('Updated', addr, '->', a[2])
                return 0
        print('No function at', addr); return 1
    elif a[0] == 'show' and len(a) == 2:
        addr = a[1].lower().zfill(8)
        if a[2] in ('matched', 'matched_hint'):
            err = verified_check(addr, a[2])
            if err:
                print('REFUSED:', err); return 1
        for r in rows:
            if r['address'] == addr:
                print(r); return 0
        print('No function at', addr); return 1
    else:
        print(__doc__); return 2
    return 0


if __name__ == '__main__':
    sys.exit(main())
