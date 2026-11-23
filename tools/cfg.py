r"""Prints settings as NAME=value lines for build.bat and ltcgbuild.bat.

Usage:  python tools\cfg.py [SOURCE.cpp]
With SOURCE, TS_FLAGS holds that file's flags: config.ini [compiler] flags, with the
// @flags line of the source (if any) applied (tools\match.py file_flags). An invalid
@flags line prints TS_FLAGERR=... instead, and the build scripts stop."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib
c = tslib.load_config()
inc = ' '.join('/I"%s"' % p for p in c['paths'].get('include_dirs', '').split(';') if p.strip())
flags = c['compiler']['flags']
err = None
if len(sys.argv) > 1:
    import match
    src = sys.argv[1]
    errs = match.flag_errors(src)
    if errs:
        err = '; '.join(errs)
    else:
        flags = match.file_flags(src, flags)
print('TS_BUILD=' + c['paths']['build_dir'])
print('TS_VCVARS=' + c['paths']['vcvars'])
print('TS_FLAGS=' + flags)
print('TS_INCLUDES=' + inc)
if err:
    print('TS_FLAGERR=' + err)
