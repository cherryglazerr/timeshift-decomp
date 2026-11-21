r"""Show everything we know about one function: its tracker row, Ghidra's decompile and
disassembly (if exported), or the raw bytes if not.
Usage: python tools\show.py ADDRESS"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib, status

if len(sys.argv) != 2:
    print(__doc__); sys.exit(2)
addr = sys.argv[1].lower().replace('0x', '').zfill(8)
cfg = tslib.load_config()
for r in status.load():
    if r['address'] == addr:
        print('status: %s | region: %s | size: %s | ghidra name: %s | name: %s | notes: %s' %
              (r['status'], r['region'], r['size'], r['ghidra_name'], r['name'], r['notes']))
        break
else:
    print('(address not in data\\status.csv)')
dd = cfg['paths'].get('decomp_dir', '')
f = os.path.join(dd, addr + '.txt') if dd else ''
if f and os.path.exists(f):
    print(open(f, encoding='utf-8', errors='replace').read())
else:
    print('(no exported decompile; showing bytes)')
    exe = tslib.Exe(cfg['paths']['exe'])
    size = 64
    for r in status.load():
        if r['address'] == addr: size = int(r['size']); break
    b = exe.read(int(addr, 16), size)
    for k in range(0, len(b), 16):
        print('%08x  %s' % (int(addr, 16) + k, b[k:k + 16].hex(' ')))
