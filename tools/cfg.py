r"""Prints settings as NAME=value lines for build.bat."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib
c = tslib.load_config()
inc = ' '.join('/I"%s"' % p for p in c['paths'].get('include_dirs', '').split(';') if p.strip())
print('TS_BUILD=' + c['paths']['build_dir'])
print('TS_VCVARS=' + c['paths']['vcvars'])
print('TS_FLAGS=' + c['compiler']['flags'])
print('TS_INCLUDES=' + inc)
