r"""Symbol consistency across verified functions (data\symbols.csv).

Usage:  python tools\symcheck.py

For every verified function, data\symbols.csv holds the symbols its compiled code refers
to, each paired with the address in the original exe it must stand for:
  self     the function's own symbol and its address
  dir32    a DIR32 relocation in the .obj: the absolute value in the original instruction
  rel32    a REL32 relocation in the .obj: the rel32 target in the original instruction
  branch   (LTCG) a call/jmp target outside the function, named from the map file
  data     (LTCG) an address operand, named from the map file
The addend our object stores at a relocation is subtracted, so the address is that of the
symbol itself. Anonymous string literals, section symbols, $ labels and static locals are
left out (tslib.anonymous_symbol).

The file is written by verify.py / ltcgcheck.py --record (one block of rows per function,
replaced on each record) and by  reverify.py --backfill-symbols. This tool reports:
  - a symbol paired with two different addresses
  - an address paired with two different symbols
counting only rows of functions that have a record in data\verified.csv; rows of other
functions are listed as stale. Exit code 0 = consistent, 1 = conflicts found.
"""
import csv, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib, match

SYMBOLS = os.path.join(tslib.ROOT, 'data', 'symbols.csv')
FIELDS = ['function', 'symbol', 'address', 'kind']


def load():
    if not os.path.exists(SYMBOLS):
        return []
    with open(SYMBOLS, newline='') as f:
        return list(csv.DictReader(f))


def save(rows):
    rows = sorted(rows, key=lambda r: (r['function'], r['kind'] != 'self', r['symbol'], r['address']))
    with open(SYMBOLS, 'w', newline='') as f:
        w = csv.DictWriter(f, FIELDS)
        w.writeheader()
        w.writerows(rows)


def rows_for(function, pairs):
    """Rows for one function from [(symbol, address int, kind)], duplicates removed."""
    seen, out = set(), []
    for sym, addr, kind in pairs:
        key = (sym, addr, kind)
        if key not in seen:
            seen.add(key)
            out.append(dict(function=function, symbol=sym, address='%08x' % addr, kind=kind))
    return out


def as_set(rows):
    return {(r['symbol'], r['address'], r['kind']) for r in rows}


def conflicts(rows):
    """[(text, set of functions involved)] for every symbol with two addresses and every
    address with two symbols."""
    by_sym, by_addr = {}, {}
    for r in rows:
        by_sym.setdefault(r['symbol'], {}).setdefault(r['address'], set()).add(r['function'])
        by_addr.setdefault(r['address'], {}).setdefault(r['symbol'], set()).add(r['function'])
    out = []
    for sym, m in sorted(by_sym.items()):
        if len(m) > 1:
            parts = ['%s (in %s)' % (a, ', '.join(sorted(fs))) for a, fs in sorted(m.items())]
            out.append(('symbol %s has %d addresses: %s' % (sym, len(m), '; '.join(parts)),
                        set().union(*m.values())))
    for addr, m in sorted(by_addr.items()):
        if len(m) > 1:
            parts = ['%s (in %s)' % (s, ', '.join(sorted(fs))) for s, fs in sorted(m.items())]
            out.append(('address %s has %d names: %s' % (addr, len(m), '; '.join(parts)),
                        set().union(*m.values())))
    return out


def live_rows(rows=None, verified=None):
    rows = load() if rows is None else rows
    verified = match.load_verified() if verified is None else verified
    return [r for r in rows if r['function'] in verified], \
           sorted({r['function'] for r in rows if r['function'] not in verified})


def conflicts_for(function, pairs):
    """Conflicts that recording `pairs` for `function` would create (or keep) against the
    other verified functions' rows. [] means it is safe to record."""
    live, _ = live_rows()
    merged = [r for r in live if r['function'] != function] + rows_for(function, pairs)
    return [t for t, fs in conflicts(merged) if function in fs]


def replace(function, pairs):
    """Write the rows of one function, replacing any it had."""
    rows = [r for r in load() if r['function'] != function] + rows_for(function, pairs)
    save(rows)


def check_all():
    """(conflict texts, stale function addresses) for the current file."""
    live, stale = live_rows()
    return [t for t, _ in conflicts(live)], stale


def main():
    if sys.argv[1:] and sys.argv[1] in ('-h', '--help'):
        print(__doc__); return 2
    rows = load()
    found, stale = check_all()
    nf = len({r['function'] for r in rows})
    print('%d symbol rows for %d functions in data\\symbols.csv.' % (len(rows), nf))
    for a in stale:
        print('  stale    rows for %s, which has no record in data\\verified.csv (ignored)' % a)
    for t in found:
        print('  CONFLICT %s' % t)
    if not found:
        print('No conflicts.')
    return 1 if found else 0


if __name__ == '__main__':
    sys.exit(main())
