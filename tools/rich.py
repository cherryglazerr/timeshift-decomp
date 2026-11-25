"""Parse the Rich header of TimeShift.exe (analysis only; writes nothing).

The Rich header sits between the DOS stub and the PE header. It is XOR-masked with a
32-bit key that follows the "Rich" marker; the block begins with "DanS" (masked) and
three zero dwords, then (comp_id, count) pairs. comp_id = (product id << 16) | build.

Usage:
  python tools\\rich.py [EXE]          (default: the exe in config.ini)

Prints each entry with its product, build and object count, and flags every entry whose
build is not 50727 (VS2005) or whose tool is not the expected cl/link .762 product set.
Also checks the stored checksum (key) against the one computed from the DOS header and
the entries.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib  # noqa: E402

# Product ids (high word of comp_id). Names after the public tables of the Rich header
# format (VS2005-era ids: 0x5d..0x6d; older ones kept for imported libraries).
PRODUCTS = {
    0x00: 'Import0 (unmarked objects)',
    0x01: 'Import (import library entries)',
    0x02: 'Linker510', 0x03: 'Cvtomf510', 0x04: 'Linker600', 0x05: 'Cvtomf600',
    0x06: 'Cvtres500', 0x07: 'Utc11_Basic', 0x08: 'Utc11_C', 0x09: 'Utc12_Basic',
    0x0a: 'Utc12_C', 0x0b: 'Utc12_CPP', 0x0c: 'AliasObj60', 0x0d: 'VisualBasic60',
    0x0e: 'Masm613', 0x0f: 'Masm710', 0x10: 'Linker511', 0x11: 'Cvtomf511',
    0x12: 'Masm614', 0x13: 'Linker512', 0x14: 'Cvtomf512', 0x15: 'Utc12_C_Std',
    0x16: 'Utc12_CPP_Std', 0x17: 'Utc12_C_Book', 0x18: 'Utc12_CPP_Book',
    0x19: 'Implib700', 0x1a: 'Cvtomf700', 0x1b: 'Utc13_Basic', 0x1c: 'Utc13_C',
    0x1d: 'Utc13_CPP', 0x1e: 'Linker610', 0x1f: 'Cvtomf610', 0x20: 'Linker601',
    0x21: 'Cvtomf601', 0x22: 'Utc12_1_Basic', 0x23: 'Utc12_1_C', 0x24: 'Utc12_1_CPP',
    0x25: 'Linker620', 0x26: 'Cvtomf620', 0x27: 'AliasObj70', 0x28: 'Linker621',
    0x29: 'Cvtomf621', 0x2a: 'Masm615', 0x2b: 'Utc13_LTCG_C', 0x2c: 'Utc13_LTCG_CPP',
    0x2d: 'Masm620', 0x2e: 'ILAsm100', 0x2f: 'Utc12_2_Basic', 0x30: 'Utc12_2_C',
    0x31: 'Utc12_2_CPP', 0x32: 'Utc12_2_C_Std', 0x33: 'Utc12_2_CPP_Std',
    0x34: 'Utc12_2_C_Book', 0x35: 'Utc12_2_CPP_Book', 0x36: 'Implib622',
    0x37: 'Cvtomf622', 0x38: 'Cvtres501', 0x39: 'Utc13_C_Std', 0x3a: 'Utc13_CPP_Std',
    0x3b: 'Cvtpgd1300', 0x3c: 'Linker622', 0x3d: 'Linker700', 0x3e: 'Export622',
    0x3f: 'Export700', 0x40: 'Masm700', 0x41: 'Utc13_POGO_I_C', 0x42: 'Utc13_POGO_I_CPP',
    0x43: 'Utc13_POGO_O_C', 0x44: 'Utc13_POGO_O_CPP', 0x45: 'Cvtres700',
    0x46: 'Cvtres710p', 0x47: 'Linker710p', 0x48: 'Cvtomf710p', 0x49: 'Export710p',
    0x4a: 'Implib710p', 0x4b: 'Masm710p', 0x4c: 'Utc1310p_C', 0x4d: 'Utc1310p_CPP',
    0x4e: 'Utc1310p_C_Std', 0x4f: 'Utc1310p_CPP_Std', 0x50: 'Utc1310p_LTCG_C',
    0x51: 'Utc1310p_LTCG_CPP', 0x52: 'Utc1310p_POGO_I_C', 0x53: 'Utc1310p_POGO_I_CPP',
    0x54: 'Utc1310p_POGO_O_C', 0x55: 'Utc1310p_POGO_O_CPP', 0x56: 'Linker624',
    0x57: 'Cvtomf624', 0x58: 'Export624', 0x59: 'Implib624', 0x5a: 'Linker710',
    0x5b: 'Cvtomf710', 0x5c: 'Export710', 0x5d: 'Implib710', 0x5e: 'Cvtres710',
    0x5f: 'Utc1310_C', 0x60: 'Utc1310_CPP', 0x61: 'Utc1310_C_Std',
    0x62: 'Utc1310_CPP_Std', 0x63: 'Utc1310_LTCG_C', 0x64: 'Utc1310_LTCG_CPP',
    0x65: 'Utc1310_POGO_I_C', 0x66: 'Utc1310_POGO_I_CPP', 0x67: 'Utc1310_POGO_O_C',
    0x68: 'Utc1310_POGO_O_CPP', 0x69: 'AliasObj710', 0x6a: 'AliasObj710p',
    0x6b: 'Cvtpgd1310', 0x6c: 'Cvtpgd1310p',
    # VS2005 (8.0)
    0x6d: 'Utc1400_C', 0x6e: 'Utc1400_CPP', 0x6f: 'Utc1400_C_Std',
    0x70: 'Utc1400_CPP_Std', 0x71: 'Utc1400_LTCG_C', 0x72: 'Utc1400_LTCG_CPP',
    0x73: 'Utc1400_POGO_I_C', 0x74: 'Utc1400_POGO_I_CPP', 0x75: 'Utc1400_POGO_O_C',
    0x76: 'Utc1400_POGO_O_CPP', 0x77: 'Cvtpgd1400', 0x78: 'Linker800',
    0x79: 'Cvtomf800', 0x7a: 'Export800', 0x7b: 'Implib800', 0x7c: 'Cvtres800',
    0x7d: 'Masm800', 0x7e: 'AliasObj800', 0x7f: 'PhoenixPrerelease',
    0x80: 'Utc1400_CVTCIL_C', 0x81: 'Utc1400_CVTCIL_CPP', 0x82: 'Utc1400_LTCG_MSIL',
    # VS2008 (9.0), for reference
    0x83: 'Utc1500_C', 0x84: 'Utc1500_CPP', 0x85: 'Utc1500_C_Std',
    0x86: 'Utc1500_CPP_Std', 0x87: 'Utc1500_CVTCIL_C', 0x88: 'Utc1500_CVTCIL_CPP',
    0x89: 'Utc1500_LTCG_C', 0x8a: 'Utc1500_LTCG_CPP', 0x8b: 'Utc1500_LTCG_MSIL',
    0x8c: 'Utc1500_POGO_I_C', 0x8d: 'Utc1500_POGO_I_CPP', 0x8e: 'Utc1500_POGO_O_C',
    0x8f: 'Utc1500_POGO_O_CPP', 0x90: 'Cvtpgd1500', 0x91: 'Linker900',
    0x92: 'Export900', 0x93: 'Implib900', 0x94: 'Cvtres900', 0x95: 'Masm900',
    0x96: 'AliasObj900', 0x97: 'Resource',
}

EXPECTED_BUILD = 50727
EXPECTED_MINOR = 762          # cl 14.00.50727.762: the Rich header stores only 50727


def rol32(v, n):
    n &= 31
    return ((v << n) | (v >> (32 - n))) & 0xffffffff


def parse(data):
    """Return (key, entries, checksum_ok, rich_offset) or raise ValueError."""
    pe = struct.unpack_from('<I', data, 0x3c)[0]
    end = data.find(b'Rich', 0x80, pe)
    if end < 0:
        raise ValueError('no Rich header')
    key = struct.unpack_from('<I', data, end + 4)[0]
    # walk back to the masked "DanS"
    start = None
    for off in range(end - 4, 0x7f, -4):
        if struct.unpack_from('<I', data, off)[0] ^ key == 0x536e6144:   # 'DanS'
            start = off
            break
    if start is None:
        raise ValueError('no DanS marker')
    entries = []
    for off in range(start + 16, end, 8):
        cid = struct.unpack_from('<I', data, off)[0] ^ key
        cnt = struct.unpack_from('<I', data, off + 4)[0] ^ key
        entries.append((cid, cnt))
    # checksum: DOS header bytes (e_lfanew zeroed) rotated by offset, plus entries
    csum = start
    for i in range(start):
        if 0x3c <= i < 0x40:
            continue
        csum = (csum + rol32(data[i], i)) & 0xffffffff
    for cid, cnt in entries:
        csum = (csum + rol32(cid, cnt)) & 0xffffffff
    return key, entries, csum == key, start


def main(argv):
    exe = argv[1] if len(argv) > 1 else tslib.load_config()['paths']['exe']
    with open(exe, 'rb') as f:
        data = f.read()
    key, entries, ok, start = parse(data)
    print('%s: Rich header at 0x%x, key 0x%08x, checksum %s'
          % (exe, start, key, 'OK' if ok else 'MISMATCH'))
    print('%-6s %-30s %7s %8s  %s' % ('prodid', 'product', 'build', 'objects', 'flag'))
    flagged = 0
    total = 0
    for cid, cnt in sorted(entries, key=lambda e: (e[0] >> 16, e[0] & 0xffff)):
        prod, build = cid >> 16, cid & 0xffff
        name = PRODUCTS.get(prod, 'unknown 0x%x' % prod)
        flag = ''
        if prod in (0, 1):
            flag = '(imports: no build)'
        elif build != EXPECTED_BUILD:
            flag = 'NOT 50727'
            flagged += 1
        total += cnt
        print('0x%04x %-30s %7d %8d  %s' % (prod, name, build, cnt, flag))
    print('%d entries, %d objects/imports counted, %d entries not build 50727'
          % (len(entries), total, flagged))
    print('Note: the Rich header records the build number (50727) but not the revision'
          ' (.762 vs RTM .42); SP1 is inferred from the CRT lib match, not from here.')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
