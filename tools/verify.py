r"""Build a source file and check every function marked with @match against the exe.

Usage:  python tools\verify.py src\file.cpp [--record] [--obj PATH]

Mark each function in the source with a comment line anywhere in the file:
    // @match ADDRESS SIZE NAME_PART [FriendlyName]
e.g.   // @match 00449d90 20 Set@C@@ C::SetPtrField
NAME_PART is any piece of the compiler's decorated name that identifies the function
(run  python tools\matchcheck.py OBJ ?  to list the decorated names).

--record   set status to 'matched' in data\status.csv for every exact match
--obj      skip the build and use an existing .obj
"""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib, matchcheck, status


def main():
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return 2
    src = a[0]
    cfg = tslib.load_config()
    if '--obj' in a:
        obj = a[a.index('--obj') + 1]
    else:
        obj = os.path.join(cfg['paths']['build_dir'], os.path.splitext(os.path.basename(src))[0] + '.obj')
        bat = os.path.join(tslib.HERE, 'build.bat')
        r = subprocess.run('"%s" "%s"' % (bat, src), shell=True)
        if r.returncode != 0:
            print('\nThe build failed, see the compiler messages above.')
            return 1
    marks = re.findall(r'@match\s+([0-9a-fA-F]+)\s+(\d+)\s+(\S+)(?:[ \t]+([^\s]+))?', open(src).read())
    if not marks:
        print('No "// @match ADDRESS SIZE NAME" lines found in', src)
        return 2
    exe = tslib.Exe(cfg['paths']['exe'])
    rows = status.load() if '--record' in a else None
    ok = 0
    print('\n%-10s %-5s %-28s %s' % ('address', 'size', 'function', 'result'))
    for addr, size, part, friendly in marks:
        va = int(addr, 16)
        st, nd = matchcheck.check(obj, part, va, int(size), exe, quiet=True)
        res = {'match': 'EXACT MATCH', 'near': 'near: %s bytes differ' % nd,
               'differ': 'differs: %s bytes' % nd, 'error': 'function not found in the object'}[st]
        print('%-10s %-5s %-28s %s' % (addr, size, part[:28], res))
        if st == 'match':
            ok += 1
            if rows is not None:
                key = addr.lower().zfill(8)
                for r in rows:
                    if r['address'] == key:
                        r['status'] = 'matched'
                        r['name'] = friendly or part
    if rows is not None:
        status.save(rows)
        print('\nRecorded %d matched function(s) in data\\status.csv' % ok)
    print('\n%d of %d match. For a mismatch, run:' % (ok, len(marks)))
    print('  python tools\\matchcheck.py %s FUNCTION_NAME ADDRESS --size SIZE' % obj)
    return 0 if ok == len(marks) else 1


if __name__ == '__main__':
    sys.exit(main())
