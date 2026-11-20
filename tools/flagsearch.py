r"""Find the compiler flags that make a function match.

Usage:  python tools\flagsearch.py SOURCE.cpp FUNCTION ADDRESS [--extra "/DFOO"] [--size N]

Compiles SOURCE with many combinations of flags and reports which ones produce
bytes identical to the original at ADDRESS. Needs a function you have already
written that you believe is correct. Takes a few minutes. Windows only.
"""
import itertools, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib, matchcheck

GRID = [
    ['/O1', '/O2', '/Ox', '/Od'],
    ['/Ob0', '/Ob1', '/Ob2'],
    ['/Oy', '/Oy-'],
    ['/GS', '/GS-'],
    ['/Gy', ''],
    ['/EHsc', ''],
]


def compile_cmd(cfg, src, out_obj, flags, extra):
    vc = cfg['paths']['vcvars']
    inc = [p for p in cfg['paths'].get('include_dirs', '').split(';') if p.strip()]
    incs = ' '.join('/I"%s"' % p for p in inc)
    cl = 'cl /nologo /c /MT %s %s %s /Fo"%s" "%s"' % (' '.join(f for f in flags if f), extra, incs, out_obj, src)
    return 'cmd /c "call "%s" >nul && %s"' % (vc, cl)


def main():
    a = sys.argv[1:]
    if len(a) < 3:
        print(__doc__)
        return 2
    src, func, va = a[0], a[1], int(a[2], 16)
    extra = a[a.index('--extra') + 1] if '--extra' in a else ''
    size = int(a[a.index('--size') + 1]) if '--size' in a else None
    cfg = tslib.load_config()
    exe = tslib.Exe(cfg['paths']['exe'])
    bdir = os.path.join(cfg['paths']['build_dir'], 'flagsearch')
    os.makedirs(bdir, exist_ok=True)
    combos = list(itertools.product(*GRID))
    print('Trying %d flag combinations...' % len(combos))
    results = []
    for n, flags in enumerate(combos):
        obj = os.path.join(bdir, 'try%03d.obj' % n)
        if os.path.exists(obj):
            os.remove(obj)
        r = subprocess.run(compile_cmd(cfg, src, obj, flags, extra), shell=True,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if not os.path.exists(obj):
            if n == 0:
                print('The first compile failed. Compiler output:\n' + r.stdout.decode('latin-1', 'replace'))
                return 1
            continue
        status, nd = matchcheck.check(obj, func, va, size, exe, quiet=True)
        if status in ('match', 'near', 'differ'):
            results.append((nd, ' '.join(f for f in flags if f)))
        if n % 20 == 19:
            print('  ...%d done' % (n + 1))
    results.sort()
    if not results:
        print('Nothing compiled, or the function name was not found in the object files.')
        return 1
    print('\nBest results (differing bytes, flags):')
    for nd, fl in results[:10]:
        print('  %4d   %s' % (nd, fl))
    if results[0][0] == 0:
        print('\nEXACT MATCH with:  %s' % results[0][1])
        print('Put these in config.ini [compiler] flags (with /c in front) and in AGENTS.md.')
        return 0
    print('\nNo exact match. Try the function again with a different source, or add --extra flags.')
    return 1


if __name__ == '__main__':
    sys.exit(main())
