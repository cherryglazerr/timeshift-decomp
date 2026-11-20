r"""Does the function I compiled match the original exe, byte for byte?

Usage:
  python tools\matchcheck.py OBJFILE FUNCTION ADDRESS [--size N]
  python tools\matchcheck.py OBJFILE FUNCTION --find

OBJFILE   the .obj the compiler produced
FUNCTION  the function's name inside the .obj (run with the name "?" to list them)
ADDRESS   where the function lives in the original exe, in hex (e.g. 00401040)
--size N  optional: the size Ghidra reported; warns if yours is a different length
--find    don't give an address; search the exe for the function instead

Bytes the linker would fill in later (calls and addresses) are ignored, because
they differ in every build. Everything else must be identical.
Exit code 0 = exact match, 1 = not a match.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib


def check(obj_path, func, va, size=None, exe=None, quiet=False):
    """Returns (status, diff_count). status: match / near / differ / error."""
    exe = exe or tslib.Exe(tslib.load_config()['paths']['exe'])
    try:
        obj = tslib.Obj(open(obj_path, 'rb').read())
    except Exception as e:
        if not quiet:
            print('Cannot read the object file:', e)
        return 'error', None
    found, names = obj.find_function(func)
    if found is None:
        if not quiet:
            if func != '?':
                print('No function called "%s" in %s.' % (func, obj_path))
            print('Functions in that file:')
            for n in names:
                print('   ', n)
        return 'error', None
    sec, start, end = found
    data, mask = tslib.masked(sec, start, end)
    extra_tail = 0
    if size is not None and 0 < size < len(data):
        # Ghidra often lists a function's jump tables / cleanup code as separate
        # functions. Compare only the part Ghidra calls this function.
        extra_tail = len(data) - size
        data, mask = data[:size], mask[:size]
    exe_bytes = exe.read(va, len(data))
    diffs = tslib.compare(data, mask, exe_bytes)
    fixed = len(data) - sum(mask)
    if not quiet:
        print('Function     : %s' % func)
        print('Your size    : %d bytes (%d ignored address bytes, %d compared)' % (len(data), sum(mask), fixed))
        if extra_tail:
            print('Note         : your object holds %d more bytes after this function (jump table or cleanup code).' % extra_tail)
            print('               Only the first %d bytes were compared, as Ghidra sizes this function.' % size)
        elif size is not None and size != len(data):
            print('Original size: %d bytes  <-- sizes differ by %+d' % (size, len(data) - size))
        print('Address      : 0x%08X' % va)
    if not diffs:
        if size is not None and size != len(data) and not extra_tail:
            if not quiet:
                print('\nBytes agree but the length differs: check the end of the function.')
            return 'differ', 0
        if not quiet:
            print('\nRESULT: EXACT MATCH')
        return 'match', 0
    if not quiet:
        print('\nRESULT: DOES NOT MATCH. %d of %d compared bytes differ.' % (len(diffs), fixed))
        print('\n offset   yours  original')
        for k, a, b in diffs[:24]:
            print('  +0x%04X   %02X     %s' % (k, a, '--' if b is None else '%02X' % b))
        if len(diffs) > 24:
            print('  ... and %d more' % (len(diffs) - 24))
        print('\nYour bytes     :', data[:48].hex(' '))
        print('Original bytes :', exe_bytes[:48].hex(' '))
        print('(addresses are shown as bytes too; the compared part is what counts)')
    near = len(diffs) <= max(2, fixed // 20)
    return ('near' if near else 'differ'), len(diffs)


def find(obj_path, func, exe):
    obj = tslib.Obj(open(obj_path, 'rb').read())
    found, names = obj.find_function(func)
    if found is None:
        print('Functions in that file:')
        for n in names:
            print('   ', n)
        return 1
    sec, start, end = found
    data, mask = tslib.masked(sec, start, end)
    # longest run of unmasked bytes with some variety is the search key
    best = (0, 0)
    i = 0
    while i < len(data):
        if mask[i]:
            i += 1
            continue
        j = i
        while j < len(data) and not mask[j]:
            j += 1
        if j - i > best[0] and len(set(data[i:j])) > 1:
            best = (j - i, i)
        i = j
    ln, off = best
    if ln < 6:
        print('Too few fixed bytes to search for this function. Give an address instead.')
        return 1
    text, tva = exe.text()
    pat = data[off:off + ln]
    hits = []
    pos = 0
    while len(hits) < 200:
        p = text.find(pat, pos)
        if p < 0:
            break
        pos = p + 1
        cand = p - off
        if cand < 0:
            continue
        d = tslib.compare(data, mask, text[cand:cand + len(data)])
        hits.append((len(d), tva + cand))
    hits.sort()
    if not hits:
        print('Not found in the exe (search key was %d bytes).' % ln)
        return 1
    print('Best places in the exe (differing bytes, address):')
    for n, a in hits[:8]:
        print('   %3d   0x%08X' % (n, a))
    return 0 if hits[0][0] == 0 else 1


def main():
    a = sys.argv[1:]
    if len(a) < 2 or a[0] in ('-h', '--help'):
        print(__doc__)
        return 2
    obj_path, func = a[0], a[1]
    if func == '?':
        check(obj_path, '?', 0, exe=object())
        return 0
    exe = tslib.Exe(tslib.load_config()['paths']['exe'])
    if '--find' in a:
        return find(obj_path, func, exe)
    if len(a) < 3:
        print(__doc__)
        return 2
    va = int(a[2], 16)
    size = int(a[a.index('--size') + 1]) if '--size' in a else None
    status, _ = check(obj_path, func, va, size, exe)
    return 0 if status == 'match' else 1


if __name__ == '__main__':
    sys.exit(main())
