r"""Show the original bytes of a function.
Usage: python tools\dump.py ADDRESS [SIZE]
Prints hex (and disassembly if you ran:  pip install capstone)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib
if len(sys.argv) < 2:
    print(__doc__); sys.exit(2)
va = int(sys.argv[1], 16)
size = int(sys.argv[2]) if len(sys.argv) > 2 else 64
exe = tslib.Exe(tslib.load_config()['paths']['exe'])
b = exe.read(va, size)
try:
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for i in md.disasm(b, va):
        print('%08x  %-24s %s %s' % (i.address, i.bytes.hex(' '), i.mnemonic, i.op_str))
except ImportError:
    for k in range(0, len(b), 16):
        print('%08x  %s' % (va + k, b[k:k + 16].hex(' ')))
    print('\n(For disassembly run: pip install capstone)')
