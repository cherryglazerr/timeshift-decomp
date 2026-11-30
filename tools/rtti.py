r"""Parse the MSVC RTTI of the original exe into class tables (analysis only).

Usage:  python tools\rtti.py [--top N] [--pilots N]

Reads TimeShift.exe through tslib.original_exe() and finds:
  type descriptors (TD)       { pVFTable, spare, ".?AV..." / ".?AU..." name }
  complete object locators    { signature 0, offset, cdOffset, pTD, pCHD }
  class hierarchy descriptors { signature 0, attributes, numBases, pBaseClassArray }
  vtables                     the dword just before a vtable points to its locator;
                              slots are read while they point into code (.text or the
                              HATRED section) and stop at a slot the code references by
                              address (the start of another table). Not references: a
                              dword that starts at a call/jmp rel32 opcode landing on a
                              known function (an address ending in e8/e9 read across a
                              call), and the operand of call/jmp dword ptr [abs] (a call
                              through one slot, as in m3dBOX)
Writes:
  data\classes.csv             Saber classes
  data\classes_middleware.csv  Havok (hk*), FMOD, CRT / std (compiler library) classes
Columns:
  class          demangled name (simple demangler; falls back to the mangled body)
  mangled        the type descriptor name
  bases          every base class from the hierarchy descriptor, ';' separated
  vtable         address of the primary vtable (locator offset 0); empty if none found
  methods        slots in the primary vtable
  method_addrs   the slot addresses, ' ' separated
  pure           slots holding _purecall (00a5d631); left out of every count below
  bytes          total size (data\status.csv) of the distinct slot functions
  matched        distinct slot functions with a matched / matched_hint / matched_asm status
  unstarted      distinct slot functions with status unstarted
  own            distinct slot functions that no base class's primary vtable has
  small          distinct slot functions under 300 bytes (by data\status.csv size)
  ltcg_suspect   distinct slot functions with ltcg_suspect set in data\status.csv
  region         region (data\status.csv) holding most distinct slot functions other than
                 _purecall (empty for a fully abstract class); the vtables themselves are
                 always in .rdata
  other_vtables  secondary vtables (multiple inheritance): offset:address:slots
Middleware: Havok (a name or namespace starting hk), FMOD, std, ATL, CRT/undname classes,
DirectX interfaces, any class whose slot functions are mostly in the havok_est,
fmod_est or runtime regions, and any class with an hk* base whose slot functions are
mostly outside the saber region. Everything else is Saber.
Prints the number of Saber classes, the classes with the most methods, and pilot
candidates: 8 to 25 distinct non-pure methods, 75%+ of them under 300 bytes, Saber region;
ranked by own methods, then share under 300 bytes, then fewest ltcg suspects.
Changes nothing except the two csv files.
"""
import array, collections, csv, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib

DATA = os.path.join(tslib.ROOT, 'data')
MATCHED = ('matched', 'matched_hint', 'matched_asm')
FIELDS = ['class', 'mangled', 'bases', 'vtable', 'methods', 'method_addrs', 'pure', 'bytes', 'matched',
          'unstarted', 'own', 'small', 'ltcg_suspect', 'region', 'other_vtables']
SMALL = 300
# _purecall (CRT): push [__pPurecall] / call _decode_pointer / ... / push 19h (_RT_PURECALL) /
# call _amsg_exit; every pure virtual slot points here
PURECALL = 0x00a5d631
# compiler library (CRT / C++ library / undname) classes without a std namespace
CRT_CLASSES = {'type_info', 'exception', 'bad_alloc', 'bad_cast', 'bad_typeid', 'bad_exception',
               '__non_rtti_object', 'DNameNode', 'charNode', 'pcharNode', 'pDNameNode',
               'DNameStatusNode', 'pairNode'}


# ---------------------------------------------------------------- demangler (type names)

PRIM = {'C': 'signed char', 'D': 'char', 'E': 'unsigned char', 'F': 'short', 'G': 'unsigned short',
        'H': 'int', 'I': 'unsigned int', 'J': 'long', 'K': 'unsigned long', 'M': 'float',
        'N': 'double', 'O': 'long double', 'X': 'void'}
PRIM_EXT = {'N': 'bool', 'J': '__int64', 'K': 'unsigned __int64', 'W': 'wchar_t'}


class Demangler:
    def __init__(self, s):
        self.s, self.i, self.names = s, 0, []

    def peek(self):
        return self.s[self.i] if self.i < len(self.s) else ''

    def take(self, n=1):
        t = self.s[self.i:self.i + n]
        self.i += n
        return t

    def number(self):
        c = self.take()
        if c == '?':
            return '-' + self.number()
        if c.isdigit():
            return str(int(c) + 1)
        v = 0
        while c and c != '@':
            v = v * 16 + (ord(c) - ord('A'))
            c = self.take()
        return str(v)

    def simple_name(self, names):
        c = self.peek()
        if c.isdigit():
            self.take()
            return names[int(c)]
        if c == '?' and self.s[self.i + 1:self.i + 2] == '$':
            self.take(2)
            saved = self.names
            self.names = []
            n = self.raw_name()
            self.names.append(n)
            args = []
            while self.peek() != '@':
                if not self.peek():
                    raise ValueError('eof in template args')
                args.append(self.type_())
            self.take()
            self.names = saved
            full = '%s<%s>' % (n, ','.join(args))
            names.append(full)
            return full
        n = self.raw_name()
        names.append(n)
        return n

    def raw_name(self):
        j = self.s.index('@', self.i)
        n = self.s[self.i:j]
        self.i = j + 1
        return n

    def qualified(self):
        parts = []
        while self.peek() != '@':
            if not self.peek():
                raise ValueError('eof in name')
            parts.append(self.simple_name(self.names))
        self.take()
        return '::'.join(reversed(parts))

    def type_(self):
        c = self.take()
        if c in PRIM:
            return PRIM[c]
        if c == '_':
            return PRIM_EXT.get(self.take(), '?')
        if c in 'VUTW':
            if c == 'W':
                self.take()
            return self.qualified()
        if c in 'PQ':
            cv = self.take()
            return self.type_() + (' const' if cv == 'B' else '') + ' *'
        if c == 'A':
            self.take()
            return self.type_() + ' &'
        if c == '$':
            k = self.take()
            if k == '0':
                return self.number()
            if k == '1':
                return '&' + self.s[self.i:]
            raise ValueError('template arg $' + k)
        if c.isdigit():
            return self.names[int(c)] if int(c) < len(self.names) else '?'
        raise ValueError('type code ' + c)


def demangle(mangled):
    body = mangled[4:] if mangled.startswith(('.?AV', '.?AU')) else mangled
    try:
        d = Demangler(body)
        return d.qualified()
    except (ValueError, IndexError):
        return body.rstrip('@')


# ---------------------------------------------------------------- RTTI parsing

class Rtti:
    def __init__(self, exe):
        self.e = exe
        self.d = exe.data
        self.code = [(va, va + size) for name, va, size, _, _ in exe.sections if name in ('.text', 'HATRED')]
        self.rdata = [(va, va + size) for name, va, size, _, _ in exe.sections if name in ('.rdata', '.data')]

    def u32(self, va):
        b = self.e.read(va, 4)
        return struct.unpack('<I', b)[0] if len(b) == 4 else None

    def in_code(self, v):
        return any(a <= v < b for a, b in self.code)

    def in_data(self, v):
        return any(a <= v < b for a, b in self.rdata)

    def va_of(self, off):
        for name, sva, size, roff, rsize in self.e.sections:
            if roff <= off < roff + rsize:
                return sva + off - roff
        return None

    def type_descriptors(self):
        """{TD address: mangled name}; validated by a common type_info vftable pointer."""
        cands = {}
        for pat in (b'.?AV', b'.?AU'):
            pos = self.d.find(pat)
            while pos >= 0:
                end = self.d.find(b'\0', pos)
                va = self.va_of(pos)
                if va is not None and end > pos:
                    cands[va - 8] = self.d[pos:end].decode('latin-1')
                pos = self.d.find(pat, pos + 1)
        vft = collections.Counter(self.u32(td) for td in cands)
        tiv = vft.most_common(1)[0][0]
        self.type_info_vftable = tiv
        return {td: n for td, n in cands.items() if self.u32(td) == tiv}

    def dwords(self, lo, hi):
        """Aligned dwords of [lo, hi) as (va, value) pairs."""
        raw = self.e.read(lo, hi - lo)
        raw = raw[:len(raw) // 4 * 4]
        arr = array.array('I')
        arr.frombytes(raw)
        return zip(range(lo, lo + 4 * len(arr), 4), arr)

    def locators(self, tds):
        """[(COL address, offset, TD, CHD)] for every complete object locator."""
        out = []
        for lo, hi in self.rdata:
            for va, v in self.dwords(lo, hi):
                if v in tds and va >= lo + 12:
                    col = va - 12
                    if self.u32(col) == 0:
                        off, chd = self.u32(col + 4), self.u32(col + 16)
                        if chd is not None and self.in_data(chd) and self.u32(chd) == 0:
                            out.append((col, off, v, chd))
        return out

    def bases(self, chd):
        n, bca = self.u32(chd + 8), self.u32(chd + 12)
        if n is None or bca is None or not (0 < n < 256):
            return []
        out = []
        for k in range(n):
            bcd = self.u32(bca + 4 * k)
            out.append(self.u32(bcd) if bcd else None)
        return out

    def code_refs(self, fn_starts=()):
        """Every dword-sized immediate in .text that points into .rdata/.data (any alignment),
        except (1) a dword that starts at an E8/E9 byte whose call/jmp rel32 lands on a known
        function start (fn_starts): that is a call instruction read as an address ending in
        e8/e9, which cut 11 vtables short; (2) the operand of call/jmp dword ptr [abs]
        (FF 15 / FF 25), which names one slot, not the start of a table."""
        refs = set()
        name, sva, size, roff, rsize = next(s for s in self.e.sections if s[0] == '.text')
        text = self.d[roff:roff + rsize]
        lo, hi = min(a for a, _ in self.rdata), max(b for _, b in self.rdata)
        for k in range(4):
            part = text[k:]
            part = part[:len(part) // 4 * 4]
            arr = array.array('I')
            arr.frombytes(part)
            for j, v in enumerate(arr):
                if not lo <= v < hi:
                    continue
                pos = k + 4 * j
                if text[pos] in (0xe8, 0xe9) and pos + 5 <= len(text):
                    rel = struct.unpack_from('<i', text, pos + 1)[0]
                    if (sva + pos + 5 + rel) & 0xffffffff in fn_starts:
                        continue
                if pos >= 2 and text[pos - 2] == 0xff and text[pos - 1] in (0x15, 0x25):
                    continue
                refs.add(v)
        return refs

    def vtable_slots(self, vt, starts, refs):
        slots = []
        va = vt
        while True:
            if va != vt and (va in starts or va in refs):
                break
            v = self.u32(va)
            if v is None or not self.in_code(v):
                break
            slots.append(v)
            va += 4
        return slots


# ---------------------------------------------------------------- classification

def is_middleware(name, mangled, region, bases=()):
    parts = name.split('<')[0].split('::')
    if region not in ('saber', '') and any(b.startswith('hk') for b in bases):
        return True                     # Havok-side subclass (e.g. a ray hit collector)
    if any(p.startswith('hk') for p in parts) or 'FMOD' in parts:
        return True
    if parts[0] in ('std', 'ATL') or parts[-1] in CRT_CLASSES:
        return True
    if parts[-1].startswith(('ID3DX', 'IDirect')) or parts[-1] == 'IUnknown':
        return True
    return region in ('havok_est', 'fmod_est', 'runtime')


def main():
    a = sys.argv[1:]
    if a and a[0] in ('-h', '--help'):
        print(__doc__); return 2
    top = int(a[a.index('--top') + 1]) if '--top' in a else 20
    npil = int(a[a.index('--pilots') + 1]) if '--pilots' in a else 5
    exe = tslib.original_exe()
    r = Rtti(exe)
    with open(os.path.join(DATA, 'status.csv'), newline='') as f:
        st = {int(x['address'], 16): x for x in csv.DictReader(f)}
    tds = r.type_descriptors()
    cols = r.locators(tds)
    col_set = {c[0]: c for c in cols}
    # vtable = slot after a dword holding a locator address
    vt_of = collections.defaultdict(list)            # TD -> [(offset, vtable)]
    for lo, hi in r.rdata:
        for va, v in r.dwords(lo, hi):
            if v in col_set:
                col, off, td, chd = col_set[v]
                vt_of[td].append((off, va + 4))
    starts = {vt for lst in vt_of.values() for _, vt in lst}
    refs = r.code_refs(fn_starts=set(st))
    chd_of = {}
    for col, off, td, chd in cols:
        chd_of.setdefault(td, chd)
    classes = {}
    for td, mangled in tds.items():
        prim, other = None, []
        for off, vt in sorted(set(vt_of.get(td, []))):
            slots = r.vtable_slots(vt, starts, refs)
            if off == 0 and prim is None:
                prim = (vt, slots)
            else:
                other.append((off, vt, slots))
        base_tds = r.bases(chd_of[td])[1:] if td in chd_of else []
        classes[td] = dict(td=td, mangled=mangled, name=demangle(mangled), prim=prim,
                           other=other, base_tds=[b for b in base_tds if b])
    rows_saber, rows_mw = [], []
    for c in classes.values():
        slots = c['prim'][1] if c['prim'] else []
        uniq = [v for v in dict.fromkeys(slots) if v != PURECALL]
        inherited = set()
        for b in c['base_tds']:
            bc = classes.get(b)
            if bc and bc['prim']:
                inherited.update(bc['prim'][1])
        info = [st.get(v) for v in uniq]
        regions = collections.Counter(x['region'] for x in info if x)
        region = regions.most_common(1)[0][0] if regions else ''
        row = {
            'class': c['name'], 'mangled': c['mangled'],
            'bases': ';'.join(classes[b]['name'] if b in classes else '%08x' % b for b in c['base_tds']),
            'vtable': '%08x' % c['prim'][0] if c['prim'] else '',
            'methods': len(slots),
            'method_addrs': ' '.join('%08x' % v for v in slots),
            'pure': sum(1 for v in slots if v == PURECALL),
            'bytes': sum(int(x['size']) for x in info if x),
            'matched': sum(1 for x in info if x and x['status'] in MATCHED),
            'unstarted': sum(1 for x in info if x and x['status'] == 'unstarted'),
            'own': sum(1 for v in uniq if v not in inherited),
            'small': sum(1 for x in info if x and int(x['size']) < SMALL),
            'ltcg_suspect': sum(1 for x in info if x and x.get('ltcg_suspect')),
            'region': region,
            'other_vtables': ' '.join('%x:%08x:%d' % (off, vt, len(s)) for off, vt, s in c['other']),
            '_uniq': len(uniq),
        }
        mw = is_middleware(c['name'], c['mangled'], region, row['bases'].split(';') if row['bases'] else ())
        (rows_mw if mw else rows_saber).append(row)
    for rows, fn in ((rows_saber, 'classes.csv'), (rows_mw, 'classes_middleware.csv')):
        rows.sort(key=lambda x: x['class'].lower())
        with open(os.path.join(DATA, fn), 'w', newline='') as f:
            w = csv.DictWriter(f, FIELDS, extrasaction='ignore')
            w.writeheader()
            w.writerows(rows)

    print('type descriptors %d, locators %d, vtables %d' % (len(tds), len(cols), len(starts)))
    print('Saber classes: %d (%d with a vtable); middleware/library classes: %d'
          % (len(rows_saber), sum(1 for x in rows_saber if x['vtable']), len(rows_mw)))
    print('\nTop %d Saber classes by virtual methods:' % top)
    print('  %-40s %8s %7s %5s %8s %8s' % ('class', 'vtable', 'methods', 'own', 'bytes', 'matched'))
    for x in sorted(rows_saber, key=lambda x: -x['methods'])[:top]:
        print('  %-40s %8s %7d %5d %8d %8d' % (x['class'][:40], x['vtable'], x['methods'], x['own'],
                                               x['bytes'], x['matched']))
    pil = [x for x in rows_saber if 8 <= x['_uniq'] <= 25 and x['region'] == 'saber'
           and x['small'] >= 0.75 * x['_uniq']]
    pil.sort(key=lambda x: (-x['own'], -x['small'] / x['_uniq'], x['ltcg_suspect'] / x['_uniq'], x['bytes']))
    print('\nPilot candidates (8-25 distinct methods, 75%%+ of them under %d bytes; %d qualify):'
          % (SMALL, len(pil)))
    print('  %-40s %8s %7s %5s %6s %8s %5s' % ('class', 'vtable', 'methods', 'own', 'small', 'bytes', 'ltcg'))
    for x in pil[:npil]:
        print('  %-40s %8s %7d %5d %3d/%-2d %8d %5d' % (x['class'][:40], x['vtable'], x['methods'], x['own'],
                                                      x['small'], x['_uniq'], x['bytes'], x['ltcg_suspect']))
    return 0


if __name__ == '__main__':
    sys.exit(main())
