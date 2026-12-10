r"""Track progress per function in data\status.csv.

  python tools\status.py summary                 counts by status and region
  python tools\status.py next [N] [MAXSIZE] [MINSIZE]   N smallest unstarted Saber functions (default 15, size 12 to 128)
  python tools\status.py set ADDRESS STATUS [NAME] [NOTE]   record a result
  python tools\status.py show ADDRESS            show one row
  python tools\status.py size ADDRESS NEWSIZE    correct a size the original bytes prove
  python tools\status.py add ADDRESS SIZE        add a row for a real function Ghidra never defined

'size' and 'add' check the original bytes and refuse unless ADDRESS+SIZE ends exactly after a
ret / ret imm16 (or after a ret followed by a switch jump table that tools\match.py jump_table
accepts) and only 0xcc / 0x90 follow up to the next 16-byte boundary. 'size' also refuses a size
that runs into the next row or breaks the size rule of an existing data\verified.csv record, and
appends "size OLD -> NEW (...)" to the row's notes. 'add' also refuses an address that has a row,
lies outside the Saber region (0x401000-0x9bd000), is not 16-aligned or overlaps a row; the new
row is region saber, status unstarted, with a note that Ghidra never defined it.

Statuses: unstarted, identified, attempted, near, matched, matched_hint, matched_asm, library, middleware, patched, ltcg
(ltcg = built with whole-program optimisation; passes values in unusual registers; set aside for later)
(matched_hint = matches, but only with a // HINT: tagged construct such as noinline)
(matched_asm  = matches, but only with a // ASM_ALLOWED: tagged construct: inline asm, code
                sections, raw code bytes)

'set ADDRESS matched', 'matched_hint' and 'matched_asm' are refused unless data\verified.csv
holds a record for that address (written only by verify.py / ltcgcheck.py --record) whose
source file still has the recorded SHA-256. A recorded status is never upgraded here
(matched_asm -> matched_hint -> matched).
"""
import csv, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib

PATH = os.path.join(tslib.ROOT, 'data', 'status.csv')
STATUSES = ['unstarted', 'identified', 'attempted', 'near', 'matched', 'matched_hint', 'matched_asm', 'library', 'middleware', 'patched', 'ltcg']
RANK = {'matched_asm': 0, 'matched_hint': 1, 'matched': 2}   # never set above the recorded one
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
    if RANK.get(wanted, -1) > RANK.get(rec['status'], -1):
        return '%s is recorded as %s; it cannot be set to %s.' % (addr, rec['status'], wanted)
    src = os.path.join(tslib.ROOT, rec['source'])
    if not os.path.exists(src):
        return 'the recorded source %s no longer exists.' % rec['source']
    if match.sha256_file(src) != rec['source_sha256']:
        return '%s changed since %s was verified; verify it again.' % (rec['source'], addr)
    return None


SABER = (0x401000, 0x9bd000)        # the Saber region of AGENTS.md's address map


def end_evidence(va, size, exe):
    r"""Why the original function at va really is `size` bytes long, or REFUSED text:
      - the range decodes to whole instructions and the last one is ret / ret imm16, ending
        exactly at va+size; or the code ends with ret / ret imm16 and a switch jump table that
        match.jump_table accepts follows it, ending exactly at va+size; and
      - the bytes from va+size to the next 16-byte boundary are all 0xcc / 0x90.
    Returns (evidence text, None) or (None, reason)."""
    import match
    end = va + size
    if size <= 0:
        return None, 'the size must be positive'
    pad = exe.read(end, -end % 16)
    if len(pad) != -end % 16 or not all(b in tslib.PAD_BYTES for b in pad):
        return None, ('the bytes from %08x to the next 16-byte boundary are not all 0xcc/0x90: %s'
                      % (end, pad.hex(' ') or 'unreadable'))
    md = match.decoder()
    if md is None:
        return None, 'capstone is needed (pip install capstone)'
    insns = match._whole(md, exe, va, size)
    if insns is not None and not match._table_refs(insns, va, end):
        last = insns[-1]
        if last.mnemonic == 'ret':
            return 'ret at %08x%s' % (last.address, (' ' + last.op_str) if last.op_str else ''), None
        return None, ('the last instruction before %08x is not ret / ret imm16: %08x %s %s'
                      % (end, last.address, last.mnemonic, last.op_str))
    info, why = match.jump_table(va, size, exe)
    if info:
        code = match._whole(md, exe, va, info['code_end'] - va)
        last = code[-1]
        if last.mnemonic != 'ret':
            return None, ('the code before the jump table at %08x ends with %s, not ret / ret imm16'
                          % (info['table'], last.mnemonic))
        return ('ret at %08x%s, then a jump table of %d entries at %08x'
                % (last.address, (' ' + last.op_str) if last.op_str else '', len(info['entries']),
                   info['table'])), None
    if why:
        return None, why
    return None, 'the range %08x..%08x does not decode to whole instructions' % (va, end)


def _note(r, text):
    r['notes'] = (r['notes'] + ' | ' + text) if r.get('notes') else text


def cmd_size(rows, addr, new):
    """status.py size ADDRESS NEWSIZE: correct a size that the original bytes prove."""
    r = next((x for x in rows if x['address'] == addr), None)
    if r is None:
        print('No function at', addr); return 1
    try:
        new = int(new, 0)
    except ValueError:
        print('REFUSED: NEWSIZE must be a number'); return 2
    old = int(r['size'])
    if new == old:
        print('REFUSED: %s is already %d bytes' % (addr, old)); return 1
    va = int(addr, 16)
    nxt = min((int(x['address'], 16) for x in rows if int(x['address'], 16) > va), default=None)
    if nxt is not None and va + new > nxt:
        print('REFUSED: %s+%d runs into the next row at %08x' % (addr, new, nxt)); return 1
    exe = tslib.original_exe()
    ev, why = end_evidence(va, new, exe)
    if why:
        print('REFUSED: %s+%d: %s' % (addr, new, why)); return 1
    import match
    rec = match.load_verified().get(addr)
    if rec is not None:
        trial = [dict(x, size=str(new)) if x is r else x for x in rows]
        bad = match.size_rule(addr, int(rec['size']), trial, exe)
        if bad:
            print('REFUSED: %s has a record of %s bytes that the new size would break: %s'
                  % (addr, rec['size'], bad)); return 1
    r['size'] = str(new)
    _note(r, 'size %d -> %d (status.py size; %s)' % (old, new, ev))
    save(rows)
    print('Updated %s size %d -> %d (%s)' % (addr, old, new, ev))
    return 0


def cmd_add(rows, addr, size):
    """status.py add ADDRESS SIZE: a row for a real function Ghidra never defined."""
    if any(x['address'] == addr for x in rows):
        print('REFUSED: %s already has a row' % addr); return 1
    try:
        size = int(size, 0)
    except ValueError:
        print('REFUSED: SIZE must be a number'); return 2
    va = int(addr, 16)
    if not SABER[0] <= va < SABER[1]:
        print('REFUSED: %s is outside the Saber region %08x-%08x' % (addr, SABER[0], SABER[1])); return 1
    if va % 16:
        print('REFUSED: %s is not on a 16-byte boundary' % addr); return 1
    for x in rows:
        xa, xs = int(x['address'], 16), int(x['size'])
        if xa < va + size and va < xa + xs:
            print('REFUSED: %s+%d overlaps the row %s (%d bytes)' % (addr, size, x['address'], xs)); return 1
    exe = tslib.original_exe()
    ev, why = end_evidence(va, size, exe)
    if why:
        print('REFUSED: %s+%d: %s' % (addr, size, why)); return 1
    row = dict(address=addr, size=str(size), ghidra_name='', region='saber', status='unstarted',
               name='', notes='not defined by Ghidra (no row in its export); added by status.py add (%s)' % ev,
               ltcg_suspect='')
    rows.append(row)
    rows.sort(key=lambda x: int(x['address'], 16))
    save(rows)
    print('Added %s, %d bytes, saber, unstarted (%s)' % (addr, size, ev))
    return 0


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
        ma = sum(1 for r in total_saber if r['status'] == 'matched_asm')
        tb = sum(int(r['size']) for r in total_saber)
        print('\nSaber code matched: %d of %d functions, %d of %d bytes (%.1f%%)' %
              (m, len(total_saber), mb, tb, 100.0 * mb / tb if tb else 0))
        if mh:
            print('Plus %d matched_hint (tagged; not counted above)' % mh)
        if ma:
            print('Plus %d matched_asm (ASM_ALLOWED; not counted above)' % ma)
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
        if a[2] in RANK:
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
    elif a[0] == 'size' and len(a) == 3:
        return cmd_size(rows, a[1].lower().zfill(8), a[2])
    elif a[0] == 'add' and len(a) == 3:
        return cmd_add(rows, a[1].lower().zfill(8), a[2])
    elif a[0] == 'show' and len(a) == 2:
        addr = a[1].lower().zfill(8)
        for r in rows:
            if r['address'] == addr:
                print(r); return 0
        print('No function at', addr); return 1
    else:
        print(__doc__); return 2
    return 0


if __name__ == '__main__':
    sys.exit(main())
