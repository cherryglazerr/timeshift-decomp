r"""Find the compiler flags that make a function match.

Usage:  python tools\flagsearch.py SOURCE.cpp FUNCTION ADDRESS [--extra "/DFOO"] [--size N]
FUNCTION may be the word ALL to test every function in the file against ADDRESS.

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


def compiler_env(cfg):
    """Environment after tools\\vcenv.bat (vcvars + cl/link version check), or exit.
    The compiler is then run by the full path in TS_CL, never by name."""
    env = dict(os.environ, TS_VCVARS=cfg['paths']['vcvars'])
    bat = os.path.join(tslib.HERE, 'vcenv.bat')
    r = subprocess.run('call "%s" && set' % bat, shell=True, env=env,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    out = r.stdout.decode('latin-1', 'replace')
    if r.returncode != 0:
        sys.exit(out.strip() or 'tools\\vcenv.bat failed')
    new = {}
    for line in out.splitlines():
        k, sep, v = line.partition('=')
        if sep and k:
            new[k] = v
    if not new.get('TS_CL'):
        sys.exit('tools\\vcenv.bat did not set TS_CL')
    return new


def compile_cmd(cfg, env, src, out_obj, flags, extra):
    inc = [p for p in cfg['paths'].get('include_dirs', '').split(';') if p.strip()]
    incs = ' '.join('/I"%s"' % p for p in inc)
    return '"%s" /nologo /c /MT %s %s %s /Fo"%s" "%s"' % (
        env['TS_CL'], ' '.join(f for f in flags if f), extra, incs, out_obj, src)


def evaluate(obj, func, va, size, exe):
    """List of (diffs, function name) for one compiled object."""
    if func == 'ALL':
        o = tslib.Obj(open(obj, 'rb').read())
        names = [s['name'] for s in o.function_symbols()]
    else:
        names = [func]
    out = []
    for nm in names:
        status, nd = matchcheck.check(obj, nm, va, size, exe, quiet=True)
        if status in ('match', 'near', 'differ'):
            out.append((nd, nm))
        elif status == 'size':                  # wrong length is never a match
            out.append((max(nd, 1), nm + ' [size differs]'))
    return out


def main():
    a = sys.argv[1:]
    if len(a) < 3:
        print(__doc__)
        return 2
    src, func, va = a[0], a[1], int(a[2], 16)
    extra = a[a.index('--extra') + 1] if '--extra' in a else ''
    size = int(a[a.index('--size') + 1]) if '--size' in a else None
    cfg = tslib.load_config()
    exe = tslib.original_exe(cfg)
    env = compiler_env(cfg)
    bdir = os.path.join(cfg['paths']['build_dir'], 'flagsearch')
    os.makedirs(bdir, exist_ok=True)
    combos = list(itertools.product(*GRID))
    print('Trying %d flag combinations...' % len(combos))
    results = []
    for n, flags in enumerate(combos):
        obj = os.path.join(bdir, 'try%03d.obj' % n)
        if os.path.exists(obj):
            os.remove(obj)
        r = subprocess.run(compile_cmd(cfg, env, src, obj, flags, extra), shell=True, env=env,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if not os.path.exists(obj):
            if n == 0:
                print('The first compile failed. Compiler output:\n' + r.stdout.decode('latin-1', 'replace'))
                return 1
            continue
        for nd, nm in evaluate(obj, func, va, size, exe):
            results.append((nd, ' '.join(f for f in flags if f), nm))
        if n % 20 == 19:
            print('  ...%d done' % (n + 1))
    results.sort()
    if not results:
        print('Nothing compiled, or the function name was not found in the object files.')
        return 1
    print('\nBest results per function (differing bytes, flags):')
    seen = {}
    for nd, fl, nm in results:
        seen.setdefault(nm, [])
        if len(seen[nm]) < 2:
            seen[nm].append((nd, fl))
    for nm, lst in sorted(seen.items(), key=lambda kv: kv[1][0][0]):
        print('  %s' % nm)
        for nd, fl in lst:
            print('     %4d   %s' % (nd, fl))
    if results[0][0] == 0:
        print('\nEXACT MATCH: %s with flags %s' % (results[0][2], results[0][1]))
        print('Put these in config.ini [compiler] flags (with /c in front) and in AGENTS.md.')
        return 0
    print('\nNo exact match. Try the function again with a different source, or add --extra flags.')
    return 1


if __name__ == '__main__':
    sys.exit(main())
