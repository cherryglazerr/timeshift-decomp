r"""Shared helpers: config, PE (exe) reading, COFF (.obj) reading, masked compare.
Pure Python 3, no extra packages."""
import configparser, hashlib, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

# SHA-256 of the retail TimeShift.exe (11,431,936 bytes). Every tool that reads the original
# goes through original_exe(), which refuses to run when config.ini [paths] exe differs.
EXE_SHA256 = '78ac1602411b39ab31f22203eb45df0236c35e8b1c59e33fabc969b617953613'


def load_config():
    cp = configparser.ConfigParser(interpolation=None)
    path = os.path.join(ROOT, 'config.ini')
    if not cp.read(path):
        sys.exit('Cannot find config.ini at ' + path)
    return cp


class Exe:
    """Reads bytes from the original exe by virtual address (VA)."""

    def __init__(self, path, sha256=None):
        if not os.path.exists(path):
            sys.exit('Cannot find the exe at: ' + path + '\nEdit config.ini [paths] exe = ...')
        d = open(path, 'rb').read()
        if sha256 is not None:
            got = hashlib.sha256(d).hexdigest()
            if got != sha256:
                sys.exit('REFUSED: %s is not the original exe.\n  SHA-256  %s\n  expected %s\n'
                         'Point config.ini [paths] exe at the retail TimeShift.exe.' % (path, got, sha256))
        self.data = d
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        nsec = struct.unpack_from('<H', d, pe + 6)[0]
        opt = struct.unpack_from('<H', d, pe + 20)[0]
        self.base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
        self.sections = []
        for i in range(nsec):
            o = pe + 24 + opt + i * 40
            name = d[o:o + 8].rstrip(b'\0').decode('latin-1')
            vsize, rva, rsize, roff = struct.unpack_from('<IIII', d, o + 8)
            self.sections.append((name, self.base + rva, max(vsize, rsize), roff, rsize))
        self.vsizes = {}
        for i in range(nsec):
            o = pe + 24 + opt + i * 40
            vsize, rva = struct.unpack_from('<II', d, o + 8)
            self.vsizes[self.base + rva] = vsize

    def section_end(self, va):
        """End VA of the section holding va, by its virtual size (None outside every section)."""
        for name, sva, size, roff, rsize in self.sections:
            if sva <= va < sva + size:
                return sva + (self.vsizes.get(sva) or size)
        return None

    def read(self, va, n):
        for name, sva, size, roff, rsize in self.sections:
            if sva <= va < sva + size:
                off = roff + (va - sva)
                return self.data[off:off + n]
        return b''

    def text(self):
        for name, sva, size, roff, rsize in self.sections:
            if name == '.text':
                return self.data[roff:roff + rsize], sva
        sys.exit('no .text section found')


_ORIGINAL = {}


def original_exe(cfg=None):
    """The original exe from config.ini, after checking its SHA-256 against EXE_SHA256."""
    cfg = cfg or load_config()
    path = cfg['paths']['exe']
    key = os.path.normcase(os.path.abspath(path))
    if key not in _ORIGINAL:
        _ORIGINAL[key] = Exe(path, EXE_SHA256)
    return _ORIGINAL[key]


def parse_ar(path):
    """Yield (member name, bytes) from a .lib archive."""
    d = open(path, 'rb').read()
    assert d[:8] == b'!<arch>\n', 'not an ar archive'
    pos = 8
    longnames = b''
    out = []
    while pos + 60 <= len(d):
        hdr = d[pos:pos + 60]
        name = hdr[:16].decode('latin-1').rstrip()
        size = int(hdr[48:58].decode().strip())
        body = d[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)
        if name == '//':
            longnames = body
            continue
        if name in ('/', ''):
            continue
        if name.startswith('/') and name[1:].isdigit():
            off = int(name[1:])
            end = longnames.index(b'\0', off) if b'\0' in longnames[off:] else len(longnames)
            name = longnames[off:end].decode('latin-1')
        else:
            name = name.rstrip('/')
        out.append((name, body))
    return out


class Obj:
    """A COFF object file (.obj) as produced by cl."""

    def __init__(self, body):
        if len(body) < 20 or struct.unpack_from('<H', body, 0)[0] != 0x14c:
            raise ValueError('not a 32-bit x86 COFF object')
        nsec, ts, symptr, nsym, optsz, chars = struct.unpack_from('<HIIIHH', body, 2)
        self.sections = []
        for i in range(nsec):
            o = 20 + optsz + i * 40
            name = body[o:o + 8].rstrip(b'\0').decode('latin-1')
            vsize, vaddr, rsize, rptr, relptr, lnptr, nrel, nln, ch = struct.unpack_from('<IIIIIIHHI', body, o + 8)
            data = body[rptr:rptr + rsize] if rptr else b''
            relocs = []
            for k in range(nrel):
                ro = relptr + k * 10
                va, si, ty = struct.unpack_from('<IIH', body, ro)
                relocs.append((va, ty, si))
            self.sections.append(dict(name=name, data=data, relocs=relocs, flags=ch))
        strtab = body[symptr + nsym * 18:] if symptr else b''
        self.symbols = []
        self.by_index = {}          # raw symbol-table index (as used by relocations) -> symbol
        i = 0
        while i < nsym:
            o = symptr + i * 18
            n8 = body[o:o + 8]
            if n8[:4] == b'\0\0\0\0':
                off = struct.unpack_from('<I', n8, 4)[0]
                nm = strtab[off:strtab.index(b'\0', off)].decode('latin-1')
            else:
                nm = n8.rstrip(b'\0').decode('latin-1')
            val, secn, typ, sc, naux = struct.unpack_from('<IhHBB', body, o + 8)
            sym = dict(name=nm, value=val, sec=secn, type=typ, cls=sc)
            self.symbols.append(sym)
            self.by_index[i] = sym
            i += 1 + naux

    def function_symbols(self):
        return [s for s in self.symbols
                if s['sec'] > 0 and s['cls'] in (2, 3) and s['type'] == 0x20]

    def find_function(self, wanted):
        """Return (section dict, start offset, end offset) for a function symbol.
        `wanted` may be given with or without leading underscore / decoration.
        The full name of the symbol found is left in self.found_name."""
        funcs = self.function_symbols()
        self.found_name = None
        if wanted == '?':
            return None, [s['name'] for s in funcs]
        exact = [s for s in funcs if s['name'] == wanted]
        if not exact:
            exact = [s for s in funcs if s['name'] in ('_' + wanted, wanted.lstrip('_'))]
        if not exact:
            exact = [s for s in funcs if wanted in s['name']]
        if not exact:
            return None, [s['name'] for s in funcs]
        if len(exact) > 1:
            names = ', '.join(s['name'] for s in exact)
            sys.exit('More than one function matches "%s": %s\nUse the full name.' % (wanted, names))
        s = exact[0]
        self.found_name = s['name']
        sec = self.sections[s['sec'] - 1]
        start = s['value']
        same = sorted(f['value'] for f in funcs if f['sec'] == s['sec'] and f['value'] > start)
        end = same[0] if same else len(sec['data'])
        if same or not (sec['flags'] & 0x1000):      # not a COMDAT: trim int3/nop padding
            while end > start + 1 and sec['data'][end - 1] in (0xCC, 0x90):
                end -= 1
        return (sec, start, end), None


def masked(sec, start, end):
    """Bytes of sec[start:end] and a 0/1 mask: 1 where the linker patches an address."""
    data = sec['data'][start:end]
    mask = bytearray(len(data))
    for va, ty, _si in sec['relocs']:
        if ty in (6, 7, 0x14, 0xB):          # DIR32, DIR32NB, REL32, SECREL
            width = 4
        elif ty == 0xA:                       # SECTION
            width = 2
        else:
            continue
        for j in range(width):
            k = va + j - start
            if 0 <= k < len(mask):
                mask[k] = 1
    return data, bytes(mask)


# Symbols left out of data\symbols.csv: names that are not stable identities.
#   .xxx / $xxx    section symbols, $SG string literals, $LN labels (jump tables)
#   ??_C@          anonymous string literals
#   @?N??func      static locals and their guard variables (?$S1@?1??func...)
ANON_SYMBOL = re.compile(r'^(?:[.$]|\?\?_C@)|@\?[0-9A-P][0-9A-P@]*\?\?')


PAD_BYTES = (0xCC, 0x90)          # int3 / nop alignment padding


def trimmed_len(data, mask):
    """Length of data without trailing int3/nop padding (address bytes are never trimmed)."""
    n = len(data)
    while n > 0 and not mask[n - 1] and data[n - 1] in PAD_BYTES:
        n -= 1
    return n


def anonymous_symbol(name):
    return bool(ANON_SYMBOL.search(name))


def obj_symbol_pairs(obj, start, size, sec, va, exe):
    """[(symbol, original address, kind)] for the DIR32/REL32 relocations of sec[start:start+size].
    The original address is computed from the original instruction field at the same offset
    (absolute value for DIR32, rel32 target for REL32), minus the addend stored in our object,
    so it is the address of the symbol itself."""
    out = []
    data = sec['data']
    for off, ty, si in sec['relocs']:
        k = off - start
        if not (0 <= k and k + 4 <= size) or ty not in (6, 0x14):
            continue
        sym = obj.by_index.get(si)
        if sym is None or anonymous_symbol(sym['name']):
            continue
        field = exe.read(va + k, 4)
        if len(field) < 4:
            continue
        orig = struct.unpack('<I', field)[0]
        addend = struct.unpack_from('<I', data, off)[0]
        if ty == 6:
            target, kind = (orig - addend) & 0xffffffff, 'dir32'
        else:
            target, kind = (orig + va + k + 4 - addend) & 0xffffffff, 'rel32'
        out.append((sym['name'], target, kind))
    return out


def compare(data, mask, exe_bytes):
    """Return list of (offset, obj_byte, exe_byte) for differing unmasked bytes.
    A short exe read counts every missing byte as different."""
    diffs = []
    for k in range(len(data)):
        if mask[k]:
            continue
        e = exe_bytes[k] if k < len(exe_bytes) else None
        if e != data[k]:
            diffs.append((k, data[k], e))
    return diffs
