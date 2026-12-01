r"""Source generator for trivial functions.

Templates
  A    scalar deleting destructors of the exact thiscall shape, destructor called by this one
       deleting destructor only; class Gen_<vtable> with its own virtual destructor
         plain module:  push esi / mov esi,ecx / call DTOR / test byte ptr [esp+8],1 / je /
                        push esi / call 007e45e0 / add esp,4 / mov eax,esi / pop esi / ret 4
         LTCG module:   push esi / mov esi,ecx / call DTOR / test byte ptr [esp+8],1 / mov eax,esi /
                        je / call 007f5290 / mov eax,esi / pop esi / ret 4
  A2   the same shapes when several deleting destructors call the same destructor: placeholder
       base Gen_<destructor address> (no vtable) with the virtual destructor, and one
       Gen_<vtable> : Gen_<destructor> per deleting destructor (implicit destructor)
  B    empty (ret / ret N) and return-constant slots of RTTI classes, under the real class
       names (src/types/<ns>_<NAME>.h, vfNN placeholders, real bases from RTTI)
  F    empty / return-constant functions with no vtable reference: free functions Gen_fn_<address>
  C    getters and setters of RTTI classes whose field offset and width the instruction fixes:
         get   mov eax, dword ptr [ecx + X] / ret                          int vfNN()
         set   mov eax, dword ptr [esp + 4] / mov dword ptr [ecx + X], eax / ret 4   void vfNN(int)
         setc  mov dword ptr [ecx + X], imm / ret                          void vfNN() (store a constant)
       The field is a typed member int unk_<X> (rule 16) of the slot's class, or of a base when X
       lies below that base's known end (C++ layout puts it there); classes are generated RTTI
       headers only (same exclusions as B). lea getters (width unknown) are not template C.

Usage (from the repo root):
  python gen\gen.py plan                  build the model, print eligibility and exclusions,
                                          write the chunk plan to scratch\gen_chunks.json
  python gen\gen.py emit CHUNK            write headers and candidate sources (no @match lines)
  (then build:  tools\build.bat src\CHUNK.cpp   and, with LTCG functions, tools\ltcgbuild.bat)
  python gen\gen.py precheck CHUNK        compare read-only (matchcheck.check / ltcgcheck.compare
                                          and the size / tail rule), log every variant in
                                          data\genlog.csv
  python gen\gen.py finalize CHUNK        rewrite the chunk's sources with @match lines for the
                                          matched functions only, drop unused headers, update
                                          data\genclasses.csv
  (then record:  python tools\verify.py src\CHUNK.cpp --record
                 python tools\ltcgcheck.py src\ltcg\CHUNK_gl.cpp --record)

Generation is deterministic from the disassembly and the RTTI tables. This script never runs
the tools and never writes data\status.csv, data\symbols.csv, data\verified.csv or
data\attempts.csv; it reads data\symbols.csv only to avoid names that would conflict.
Plain sources are never linked into the LTCG build (their factories call operator new; a
caller outside /GL makes LTCG drop the stand-in's eax convention).
"""
import csv, json, os, re, struct, sys, collections

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import tslib  # noqa: E402
import capstone  # noqa: E402

DATA = os.path.join(ROOT, 'data')
GENLOG = os.path.join(DATA, 'genlog.csv')
GENCLASSES = os.path.join(DATA, 'genclasses.csv')
TYPES = os.path.join(ROOT, 'src', 'types')
TYPES_GEN = os.path.join(TYPES, 'gen')
GEN_FN_H = os.path.join(ROOT, 'src', 'gen_fn.h')
NOGL_LIST = os.path.join(ROOT, 'src', 'ltcg', 'nogl.txt')
CHUNKS = os.path.join(ROOT, 'scratch', 'gen_chunks.json')
PURECALL = 0x00a5d631
MAX_VARIANTS = 4
CHUNK_SIZE = 60
# deleting destructors whose Gen_<vtable> start is uncertain (besides slot >= 2), see AGENTS.md
UNCERTAIN_SDD = {'00919780', '0042f590', '0083a2b0'}

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


# ---------------------------------------------------------------------------------------
# Inputs

class World:
    def __init__(self):
        self.exe = tslib.original_exe()
        self.status = list(csv.DictReader(open(os.path.join(DATA, 'status.csv'), newline='')))
        self.by_addr = {int(r['address'], 16): r for r in self.status}
        self.rtti_slot = set()
        self.classes = {}
        for fn in ('classes.csv', 'classes_middleware.csv'):
            for r in csv.DictReader(open(os.path.join(DATA, fn), newline='')):
                r['middleware'] = fn != 'classes.csv'
                self.classes[r['class']] = r
                for a in r['method_addrs'].split():
                    self.rtti_slot.add(int(a, 16))
        self.named = {}
        for r in csv.DictReader(open(os.path.join(DATA, 'symbols.csv'), newline='')):
            self.named.setdefault(int(r['address'], 16), r['symbol'])
        self.genlog = set()
        if os.path.exists(GENLOG):
            self.genlog = {r['address'] for r in csv.DictReader(open(GENLOG, newline=''))}
        rd = [s for s in self.exe.sections if s[0] == '.rdata'][0]
        self.rlo, self.rhi = rd[1], rd[1] + rd[2]
        self.rdata = self.exe.read(self.rlo, rd[2])
        self.refs = collections.defaultdict(list)
        for off in range(0, len(self.rdata) - 3, 4):
            v = struct.unpack_from('<I', self.rdata, off)[0]
            if self.is_code(v):
                self.refs[v].append(self.rlo + off)
        self.vt_starts = self._vtable_starts()
        self.decl = set()                    # struct/class names declared in hand-written headers
        for f in os.listdir(TYPES):
            if f.endswith('.h'):
                txt = open(os.path.join(TYPES, f), errors='replace').read()
                if txt.startswith('// Generated by gen\\gen.py'):
                    continue
                for m in re.finditer(r'\b(?:struct|class)\s+(\w+)', txt):
                    self.decl.add(m.group(1))

    def is_code(self, v):
        return 0x401000 <= v < 0x9cb000

    def is_rdata(self, v):
        return self.rlo <= v < self.rhi

    def dword(self, va):
        return struct.unpack_from('<I', self.rdata, va - self.rlo)[0]

    def _vtable_starts(self):
        text, tva = self.exe.text()
        out = set()
        for m in re.finditer(rb'\xc7([\x00-\x03\x06\x07]|[\x40-\x43\x45-\x47].)', text, re.S):
            o = m.end()
            if o + 4 <= len(text):
                v = struct.unpack_from('<I', text, o)[0]
                if self.is_rdata(v) and self.is_code(self.dword(v)):
                    out.add(v)
        return out

    def has_locator(self, vt):
        prev = self.dword(vt - 4)
        return self.is_rdata(prev) and self.dword(prev) == 0

    def vtable_of(self, fva):
        refs = self.refs.get(fva, [])
        if len(refs) != 1:
            return None, 'referenced from %d .rdata slots' % len(refs)
        p = refs[0]
        while p not in self.vt_starts:
            if not self.is_code(self.dword(p - 4)):
                return None, 'no code-stored vtable start before the slot'
            p -= 4
        return (p, (refs[0] - p) // 4), None

    def insns(self, fva, size):
        ins = list(md.disasm(self.exe.read(fva, size), fva))
        while ins and ins[-1].mnemonic in ('int3', 'nop'):
            ins.pop()
        return ins

    def size_of(self, fva):
        r = self.by_addr.get(fva)
        return int(r['size']) if r else None

    def bases(self, k):
        r = self.classes.get(k)
        return [b for b in r['bases'].split(';') if b] if r else []

    def slots(self, k):
        r = self.classes.get(k)
        return [int(a, 16) for a in r['method_addrs'].split()] if r else []

    def is_deleting_dtor(self, fva):
        n = self.size_of(fva)
        if not n or n > 400:
            return False
        t = text_of(self.insns(fva, n))
        flag = any(re.match(r'test byte ptr \[esp \+ (0x[0-9a-f]+|\d+)\], [12]$', x) for x in t) or \
            (any(re.match(r'mov (bl|al|cl|dl), byte ptr \[esp', x) for x in t) and
             any(re.match(r'test (bl|al|cl|dl), [12]$', x) for x in t))
        return flag and bool(t) and t[-1] == 'ret 4'


def text_of(ins):
    return [(i.mnemonic + ' ' + i.op_str).strip() for i in ins]


# ---------------------------------------------------------------------------------------
# Shapes

SDD_PLAIN = ['push esi', 'mov esi, ecx', 'call D', 'test byte ptr [esp + 8], 1', 'je J',
             'push esi', 'call 0x7e45e0', 'add esp, 4', 'mov eax, esi', 'pop esi', 'ret 4']
SDD_LTCG = ['push esi', 'mov esi, ecx', 'call D', 'test byte ptr [esp + 8], 1', 'mov eax, esi',
            'je J', 'call 0x7f5290', 'mov eax, esi', 'pop esi', 'ret 4']


def match_sdd(t):
    for kind, pat in (('plain', SDD_PLAIN), ('ltcg', SDD_LTCG)):
        if len(t) != len(pat):
            continue
        dtor, ok = None, True
        for x, p in zip(t, pat):
            if p == 'call D':
                m = re.match(r'call 0x([0-9a-f]+)$', x)
                ok = bool(m)
                if m:
                    dtor = int(m.group(1), 16)
            elif p == 'je J':
                ok = x.startswith('je ')
            else:
                ok = x == p
            if not ok:
                break
        if ok:
            return kind, dtor
    return None, None


RET = re.compile(r'^ret(?: (0x[0-9a-f]+|\d+))?$')


def match_const(t):
    """(ret type, return expression or None, stack bytes) for an empty / return-constant body."""
    if not t:
        return None
    m = RET.match(t[-1])
    if not m:
        return None
    n = int(m.group(1), 0) if m.group(1) else 0
    if n % 4:
        return None
    body = t[:-1]
    if not body:
        return ('void', None, n)
    if len(body) != 1:
        return None
    b = body[0]
    if b == 'xor eax, eax':
        return ('int', '0', n)
    if b == 'or eax, 0xffffffff':
        return ('int', '-1', n)
    if b == 'xor al, al':
        return ('bool', 'false', n)
    m = re.match(r'mov al, (0x[0-9a-f]+|\d+)$', b)
    if m:
        return ('bool', 'true', n) if int(m.group(1), 0) == 1 else None
    m = re.match(r'mov eax, (0x[0-9a-f]+|\d+)$', b)
    if m:
        v = int(m.group(1), 0)
        if 0x400000 <= v < 0x1200000:        # looks like an address: needs a symbol
            return None
        if v >= 0x80000000:
            v -= 1 << 32
        return ('int', str(v), n)
    if b == 'fldz':
        return ('float', '0.0f', n)
    if b == 'fld1':
        return ('float', '1.0f', n)
    return None


OFF = r'(0x[0-9a-f]+|\d+)'
GET_RX = re.compile(r'^mov eax, dword ptr \[ecx \+ %s\]$' % OFF)
SET_RX = re.compile(r'^mov dword ptr \[ecx \+ %s\], eax$' % OFF)
SETC_RX = re.compile(r'^mov dword ptr \[ecx \+ %s\], %s$' % (OFF, OFF))


def match_getset(t):
    """(kind, offset, value, ret type, nargs) for a template-C getter / setter, else None."""
    def ok(off):
        return off % 4 == 0 and off >= 4
    if len(t) == 2 and t[1] == 'ret':
        m = GET_RX.match(t[0])
        if m and ok(int(m.group(1), 0)):
            return ('get', int(m.group(1), 0), None, 'int', 0)
        m = SETC_RX.match(t[0])
        if m and ok(int(m.group(1), 0)):
            v = int(m.group(2), 0)
            if 0x400000 <= v < 0x1200000:            # looks like an address: needs a symbol
                return None
            if v >= 0x80000000:
                v -= 1 << 32
            return ('setc', int(m.group(1), 0), v, 'void', 0)
    if len(t) == 3 and t[0] == 'mov eax, dword ptr [esp + 4]' and t[2] == 'ret 4':
        m = SET_RX.match(t[1])
        if m and ok(int(m.group(1), 0)):
            return ('set', int(m.group(1), 0), None, 'void', 1)
    return None


def field_name(off):
    return 'unk_%02x' % off


# ---------------------------------------------------------------------------------------
# Names

def ns_split(k):
    parts = k.split('::')
    return parts[:-1], parts[-1]


def hdr_name(k):
    return k.replace('::', '_')


def mangle_scope(k):
    ns, short = ns_split(k)
    return '@'.join([short] + list(reversed(ns)))


def params(n):
    return ', '.join('int a%d' % i for i in range(n))


def sig(rt, name, n):
    return '%s %s(%s)' % (rt, name, params(n))


def gen_cls(addr):
    return 'Gen_' + addr


# ---------------------------------------------------------------------------------------
# Model

def build_model(w):
    """All eligible functions (including ones already logged by earlier runs, so headers are
    stable across chunks) and the exclusions, counted by reason."""
    skipped = collections.defaultdict(list)
    funcs = []
    # every shape in the Saber region (destructor sharing is decided over all of them)
    shapes = {}
    for r in w.status:
        if r['region'] != 'saber' or int(r['size']) > 64:
            continue
        a = int(r['address'], 16)
        shapes[a] = text_of(w.insns(a, int(r['size'])))
    sdd = {}
    for a, t in shapes.items():
        kind, dtor = match_sdd(t)
        if kind:
            sdd[a] = (kind, dtor)
    users = collections.defaultdict(list)
    for a, (kind, dtor) in sdd.items():
        users[dtor].append(a)

    def open_func(a):
        r = w.by_addr[a]
        return r['region'] == 'saber' and int(r['size']) < 100 and \
            (r['status'] == 'unstarted' or '%08x' % a in w.genlog)

    # ---- A and A2
    for a in sorted(sdd):
        if not open_func(a):
            continue
        kind, dtor = sdd[a]
        tpl = 'A' if len(users[dtor]) == 1 else 'A2'
        why = None
        if a in w.rtti_slot:
            why = 'slot of an RTTI class'
        elif w.named.get(a) and '%08x' % a not in w.genlog:
            why = 'already named in symbols.csv'
        elif dtor in w.rtti_slot or (w.named.get(dtor) and not w.named[dtor].startswith('??1Gen_')):
            why = 'destructor already named'
        elif tpl == 'A2' and any(u in w.rtti_slot for u in users[dtor]):
            why = 'destructor shared with an RTTI class'
        if not why:
            vt, why = w.vtable_of(a)
            if vt and w.has_locator(vt[0]):
                vt, why = None, 'vtable of an RTTI class'
        if why:
            skipped[(tpl, why)].append('%08x' % a)
            continue
        f = dict(address='%08x' % a, size=int(w.by_addr[a]['size']), template=tpl, module=kind,
                 vtable='%08x' % vt[0], slot=vt[1], dtor='%08x' % dtor,
                 cls=gen_cls('%08x' % vt[0]), group='D%08x' % dtor if tpl == 'A2' else 'A%08x' % a)
        f['base'] = gen_cls(f['dtor']) if tpl == 'A2' else None
        funcs.append(f)

    # ---- B and F
    slot_owner = collections.defaultdict(list)
    for k, r in w.classes.items():
        for i, s in enumerate(w.slots(k)):
            slot_owner[s].append((k, i))
    def rtti_owner(a, tpl):
        """(class, slot, root) of an RTTI slot function, or None after recording why not."""
        own = slot_owner[a]
        if any(w.classes[k]['middleware'] for k, i in own):
            skipped[(tpl, 'Havok / middleware class')].append('%08x' % a)
            return None
        names = {k for k, i in own}
        roots = [k for k in names if not (set(w.bases(k)) & names)]
        slots_ = {i for k, i in own}
        if len(roots) != 1 or len(slots_) != 1:
            skipped[(tpl, 'owner class or slot ambiguous')].append('%08x' % a)
            return None
        if len(w.refs.get(a, [])) > len(own) and '%08x' % a not in w.genlog:
            # each owner's vtable refers to it once; any further .rdata reference is a table of
            # another class (not checked before gen12, so earlier runs are left as they are)
            skipped[(tpl, 'also in a non-RTTI vtable (multi-vtable slot)')].append('%08x' % a)
            return None
        k = roots[0]
        chain = [k] + w.bases(k)
        hand = [c2 for c2 in chain if re.sub(r'<.*', '', ns_split(c2)[1]) in w.decl]
        if hand:
            skipped[(tpl, 'class in a hand-written header (%s)' % hand[0])].append('%08x' % a)
            return None
        if any(w.classes.get(c2, {}).get('other_vtables') for c2 in chain):
            skipped[(tpl, 'multiple inheritance')].append('%08x' % a)
            return None
        return k, list(slots_)[0], chain[-1]

    for a in sorted(shapes):
        if a in sdd or not open_func(a):
            continue
        c = match_const(shapes[a])
        if not c:
            gs = match_getset(shapes[a])
            if gs and a in w.rtti_slot and not w.named.get(a):
                o = rtti_owner(a, 'C')
                if o:
                    kind, off, val, rt, n = gs
                    funcs.append(dict(address='%08x' % a, size=int(w.by_addr[a]['size']), module='plain',
                                      rettype=rt, expr=None, nargs=n, template='C', kind=kind, off=off,
                                      value=val, cls=o[0], slot=o[1], root=o[2], group='H' + o[2]))
            continue
        rt, expr, n = c
        base = dict(address='%08x' % a, size=int(w.by_addr[a]['size']), module='plain',
                    rettype=rt, expr=expr, nargs=n // 4)
        if a in w.rtti_slot:
            o = rtti_owner(a, 'B')
            if o:
                funcs.append(dict(base, template='B', cls=o[0], slot=o[1], root=o[2], group='H' + o[2]))
            continue
        refs = w.refs.get(a, [])
        if refs:
            vt, why = w.vtable_of(a)
            if vt is None:
                skipped[('B', why)].append('%08x' % a)
            elif w.has_locator(vt[0]):
                skipped[('B', 'RTTI vtable slot beyond the slots in classes.csv')].append('%08x' % a)
            else:
                skipped[('B', 'slot of a non-RTTI vtable (not in stage 1)')].append('%08x' % a)
            continue
        funcs.append(dict(base, template='F', cls=None, group='F'))

    # ---- B and C: one signature per slot of a hierarchy; conflicts are skipped
    sigs = collections.defaultdict(set)
    for f in funcs:
        if f['template'] in ('B', 'C'):
            sigs[(f['root'], f['slot'])].add((f['rettype'], f['nargs']))
    keep = []
    for f in funcs:
        if f['template'] in ('B', 'C') and len(sigs[(f['root'], f['slot'])]) > 1:
            skipped[(f['template'], 'signature conflict in the hierarchy slot')].append(f['address'])
            continue
        keep.append(f)
    c_layout(w, [f for f in keep if f['template'] == 'C'])
    return keep, skipped


def class_start(w, k, fields):
    """Offset where class k's own members begin: 4 (vptr) for a root, else the end of its base
    (the base's start or its last known field, rounded up to 4)."""
    bs = w.bases(k)
    if not bs:
        return 4
    return class_end(w, bs[0], fields)


def class_end(w, k, fields):
    end = class_start(w, k, fields)
    for off in fields.get(k, ()):
        end = max(end, off + 4)
    return (end + 3) & ~3


def c_layout(w, cfuncs):
    """Place every template-C field (f['field_cls']): in the slot's class, moved to the base
    while the offset lies below that base's known end. Iterates until stable."""
    for f in cfuncs:
        f['field_cls'] = f['cls']
    for _ in range(100):
        fields = collections.defaultdict(set)
        for f in cfuncs:
            fields[f['field_cls']].add(f['off'])
        moved = False
        for f in cfuncs:
            k = f['field_cls']
            bs = w.bases(k)
            if bs and f['off'] < class_end(w, bs[0], fields):
                f['field_cls'] = bs[0]
                moved = True
        if not moved:
            return
    raise RuntimeError('template C layout did not settle')


def rtti_hierarchy(w, funcs):
    """class -> declaration lines for every RTTI class a template-B function needs (with
    all its bases)."""
    need = set()
    for f in funcs:
        if f['template'] in ('B', 'C'):
            need.update([f['cls']] + w.bases(f['cls']))
    hsig = {}
    for f in funcs:
        if f['template'] in ('B', 'C'):
            hsig[(f['root'], f['slot'])] = (f['rettype'], f['nargs'])
    # template-C fields: class -> offset -> functions using it
    fields = collections.defaultdict(lambda: collections.defaultdict(list))
    for f in funcs:
        if f['template'] == 'C':
            fields[f['field_cls']][f['off']].append(f)
    flat = {k: set(v) for k, v in fields.items()}
    out = {}
    for k in sorted(need):
        bs = w.bases(k)
        base = bs[0] if bs else None
        root = (bs[-1] if bs else k)
        slots = w.slots(k)
        bslots = w.slots(base) if base else []
        dtor_slots = set()
        for c in [k] + bs:
            for i, s in enumerate(w.slots(c)):
                if s != PURECALL and w.is_deleting_dtor(s):
                    dtor_slots.add(i)
        lines = []
        have_dtor = False
        for i, s in enumerate(slots):
            if i < len(bslots) and bslots[i] == s:
                continue                         # inherited unchanged
            name = 'vf%02d' % i
            if i in dtor_slots and s != PURECALL:
                if not have_dtor:
                    lines.append(('virtual ~%s();' % ns_split(k)[1], 'slot %d: %08x (deleting)' % (i, s)))
                    have_dtor = True
                continue
            rt, n = hsig.get((root, i), ('void', 0))
            if s == PURECALL:
                lines.append(('virtual %s = 0;' % sig(rt, name, n), 'slot %d: pure' % i))
            else:
                lines.append(('virtual %s;' % sig(rt, name, n), 'slot %d: %08x' % (i, s)))
        if fields.get(k):
            # typed members from template C (rule 16): unknown ranges as int unk_<off>[n]
            pos = class_start(w, k, flat)
            for off in sorted(fields[k]):
                if off > pos:
                    lines.append(('int %s[%d];' % (field_name(pos), (off - pos) // 4), '+0x%02x unknown' % pos))
                use = ', '.join('%s vf%02d %s' % ({'get': 'read by', 'set': 'set by', 'setc': 'constant from'}[f['kind']],
                                                  f['slot'], f['address'])
                                for f in sorted(fields[k][off], key=lambda f: f['address']))
                lines.append(('int %s;' % field_name(off), '+0x%02x (%s)' % (off, use)))
                pos = off + 4
        out[k] = dict(base=base, lines=lines, vtable=w.classes[k]['vtable'], mangled=w.classes[k]['mangled'])
    return out


# ---------------------------------------------------------------------------------------
# Chunks

def cmd_plan():
    w = World()
    funcs, skipped = build_model(w)
    open_ = [f for f in funcs if f['address'] not in w.genlog]
    by = collections.Counter(f['template'] for f in funcs)
    print('model: %s; not yet tried: %s' % (dict(by), dict(collections.Counter(f['template'] for f in open_))))
    print('excluded:')
    for (tpl, why), lst in sorted(skipped.items()):
        print('  %-3s %-62s %4d  %s' % (tpl, why, len(lst), ' '.join(lst[:8]) + (' ...' if len(lst) > 8 else '')))
    # chunks: whole groups, order A2 groups, then B hierarchies, then F; first-fit to CHUNK_SIZE
    groups = collections.OrderedDict()
    order = {'A': 0, 'A2': 1, 'B': 2, 'C': 3, 'F': 4}
    for f in sorted([f for f in open_ if f['template'] in order],
                    key=lambda f: (order[f['template']], f['group'], f['address'])):
        groups.setdefault((f['template'], f['group']), []).append(f)
    chunks, cur, cur_t = [], [], None
    n0 = existing_chunks()
    for (tpl, g), fs in groups.items():
        if cur and (tpl != cur_t or len(cur) + len(fs) > CHUNK_SIZE):
            chunks.append(cur)
            cur = []
        cur += fs
        cur_t = tpl
    if cur:
        chunks.append(cur)
    plan = collections.OrderedDict()
    for i, c in enumerate(chunks):
        plan['gen%d' % (n0 + 1 + i)] = c
    json.dump(dict(model=funcs, chunks=plan), open(CHUNKS, 'w'), indent=1)
    for name, c in plan.items():
        print('%s: %d functions, template %s, modules %s' % (
            name, len(c), c[0]['template'], dict(collections.Counter(f['module'] for f in c))))
    print('-> %s' % CHUNKS)


def existing_chunks():
    n = 1
    for d in (os.path.join(ROOT, 'src'), os.path.join(ROOT, 'src', 'ltcg')):
        for f in os.listdir(d):
            m = re.match(r'gen(\d+)(_gl)?\.cpp$', f)
            if m:
                n = max(n, int(m.group(1)))
    return n


def load_chunk(name):
    d = json.load(open(CHUNKS))
    return d['model'], d['chunks'][name], d


def mangled_part(f):
    if f['template'] in ('A', 'A2'):
        return '??_G%s@@' % f['cls']
    if f['template'] in ('B', 'C'):
        return '?vf%02d@%s@@' % (f['slot'], mangle_scope(f['cls']))
    return '?Gen_fn_%s@@' % f['address']


def friendly(f):
    if f['template'] in ('A', 'A2'):
        return "%s::`scalar deleting destructor'" % f['cls']
    if f['template'] in ('B', 'C'):
        return '%s::vf%02d' % (f['cls'], f['slot'])
    return 'Gen_fn_%s' % f['address']


def variants(f):
    """Up to MAX_VARIANTS definitions, deterministic (None: emitted by the compiler)."""
    if f['template'] in ('A', 'A2'):
        return [None]
    if f['template'] == 'C':
        fld = field_name(f['off'])
        body = {'get': 'return %s;' % fld, 'set': '%s = a0;' % fld,
                'setc': '%s = %s;' % (fld, f['value'])}[f['kind']]
        return ['%s %s::vf%02d(%s)\n{\n    %s\n}' % (f['rettype'], f['cls'], f['slot'], params(f['nargs']), body)]
    body ='{\n}' if f['expr'] is None else '{\n    return %s;\n}' % f['expr']
    if f['template'] == 'B':
        return ['%s %s::%s(%s)\n%s' % (f['rettype'], f['cls'], 'vf%02d' % f['slot'], params(f['nargs']), body)]
    cc = '__stdcall ' if f['nargs'] else ''
    return ['%s %sGen_fn_%s(%s)\n%s' % (f['rettype'], cc, f['address'], params(f['nargs']), body)]


def fn_decl(f):
    cc = '__stdcall ' if f['nargs'] else ''
    return '%s %sGen_fn_%s(%s);' % (f['rettype'], cc, f['address'], params(f['nargs']))


# ---------------------------------------------------------------------------------------
# Writing

def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', newline='\r\n') as f:
        f.write(text)


def gen_header(name, base, members, batch, vtable):
    g = 'TYPES_GEN_%s_H' % name[4:].upper()
    if vtable:
        intro = ['// Generated by gen\\gen.py (%s). Placeholder for the class whose vtable is at %s' % (batch, vtable),
                 '// (no RTTI locator: real name unknown, listed in data/genclasses.csv). Only the slots',
                 '// generated so far are declared, not in vtable order; members unknown.']
    else:
        intro = ['// Generated by gen\\gen.py (%s). Placeholder base for the classes whose deleting' % batch,
                 '// destructors all call the destructor at %s; its vtable is unknown. Listed in' % name[4:],
                 '// data/genclasses.csv (empty vtable column); members unknown.']
    lines = intro + ['#ifndef %s' % g, '#define %s' % g]
    if base:
        lines.append('#include "%s.h"' % base)
    lines += ['', 'struct %s%s {' % (name, ' : %s' % base if base else '')]
    for decl, comment in members:
        if decl.startswith('//'):
            lines.append('    %s; %s' % (decl, comment))
        else:
            lines.append('    %-40s // %s' % (decl, comment))
    lines += ['};', '', '#endif', '']
    return '\n'.join(lines)


def rtti_header(k, info):
    ns, short = ns_split(k)
    g = 'TYPES_%s_H' % hdr_name(k).upper()
    base = info['base']
    lines = ['// Generated by gen\\gen.py from RTTI: %s (%s), vtable %s%s.' % (
                 k, info['mangled'], info['vtable'] or 'not found', ', base ' + base if base else ', no base classes'),
             '// Slots whose signature is unknown are declared virtual void vfNN(); slots inherited',
             '// unchanged are not repeated. ' + (
                 'Members: only the fields generated getters/setters use.'
                 if any(not d.startswith('virtual') for d, c in info['lines']) else 'Members unknown.'),
             '#ifndef %s' % g, '#define %s' % g]
    if base:
        lines.append('#include "%s.h"' % hdr_name(base))
    lines.append('')
    for n in ns:
        lines.append('namespace %s {' % n)
    if ns:
        lines.append('')
    bdecl = ''
    if base:
        bdecl = ' : ' + ('::' + base if '::' in base or ns else base)
    if info['lines']:
        lines.append('struct %s%s {' % (short, bdecl))
        for decl, comment in info['lines']:
            lines.append('    %-44s // %s' % (decl, comment))
        lines.append('};')
    else:
        lines.append('struct %s%s {' % (short, bdecl))
        lines.append('};')
    if ns:
        lines.append('')
    for n in ns:
        lines.append('}')
    lines += ['', '#endif', '']
    return '\n'.join(lines)


def emit(name, model, chunk, final, w=None):
    w = w or World()
    tag = '// @match' if final else '// gen-candidate'
    mark = lambda f: '%s %s %d %s %s' % (tag, f['address'], f['size'], mangled_part(f), friendly(f))
    # --- headers: Gen classes of this chunk (whole groups), RTTI classes of its hierarchies
    gen_members = collections.OrderedDict()
    for f in sorted(chunk, key=lambda f: f.get('cls') or ''):
        if f['template'] == 'A':
            gen_members.setdefault((f['cls'], None, f['vtable']), []).append(
                ('virtual ~%s();' % f['cls'], '%s; scalar deleting destructor %s (slot %d)' % (f['dtor'], f['address'], f['slot'])))
        elif f['template'] == 'A2':
            gen_members.setdefault((f['base'], None, None), [('virtual ~%s();' % f['base'], f['dtor'])])
            gen_members.setdefault((f['cls'], f['base'], f['vtable']), []).append(
                ('// implicit destructor', 'scalar deleting destructor %s (slot %d)' % (f['address'], f['slot'])))
    for (k, base, vt), mem in gen_members.items():
        write(os.path.join(TYPES_GEN, k + '.h'), gen_header(k, base, mem, name, vt))
    hier = rtti_hierarchy(w, [f for f in model if f['template'] in ('B', 'C')])
    need = set()
    for f in chunk:
        if f['template'] in ('B', 'C'):
            need.update([f['cls']] + w.bases(f['cls']))
    for k in sorted(need):
        write(os.path.join(TYPES, hdr_name(k) + '.h'), rtti_header(k, hier[k]))
    fns = [f for f in model if f['template'] == 'F']
    if any(f['template'] == 'F' for f in chunk):
        L = ['// Generated by gen\\gen.py: free functions with no vtable reference, called directly.',
             '// Gen_fn_<address> are PLACEHOLDER names (rule 17); signatures from the disassembly',
             '// (ret N = __stdcall with N/4 int arguments).',
             '#ifndef GEN_FN_H', '#define GEN_FN_H', '']
        L += ['%-48s // %s' % (fn_decl(f), f['address']) for f in fns]
        L += ['', '#endif', '']
        write(GEN_FN_H, '\n'.join(L))
    # --- plain source
    plain = [f for f in chunk if f['module'] == 'plain']
    ltcg = [f for f in chunk if f['module'] == 'ltcg']
    L = ['// Generated by gen\\gen.py (%s). Built plain; never linked into the LTCG build (its' % name,
         '// factories call operator new, and a caller outside /GL makes LTCG drop the stand-in\'s',
         '// eax convention: src/ltcg/batch14_gl.cpp clone slots).']
    incs = sorted({'types/gen/%s.h' % f['cls'] for f in plain if f['template'] in ('A', 'A2')} |
                  {'types/%s.h' % hdr_name(f['cls']) for f in plain if f['template'] in ('B', 'C')})
    L += ['#include "%s"' % i for i in incs]
    if any(f['template'] == 'F' for f in plain):
        L.append('#include "gen_fn.h"')
    L.append('')
    for f in sorted(plain, key=lambda f: f['address']):
        L.append(mark(f))
        v = variants(f)[f.get('variant', 0)]
        L.append('// (emitted by the compiler with the vtable; the factory below builds it)' if v is None else v)
        L.append('')
    fac = [f for f in plain if f['template'] in ('A', 'A2')]
    if fac:
        L += ['// ---------------------------------------------------------------------------',
              '// Factories: they build the vtables, so that the deleting destructors are emitted.', '']
        for f in sorted(fac, key=lambda f: f['address']):
            L.append('%s *GenNew_%s() { return new %s; }' % (f['cls'], f['vtable'], f['cls']))
        L.append('')
    src_plain = os.path.join(ROOT, 'src', name + '.cpp')
    if plain:
        write(src_plain, '\n'.join(L))
    elif os.path.exists(src_plain):
        os.remove(src_plain)
    # --- LTCG source + stubs
    gl = os.path.join(ROOT, 'src', 'ltcg', name + '_gl.cpp')
    st = os.path.join(ROOT, 'src', 'ltcg', 'nogl', name + '_stubs.cpp')
    lines = open(NOGL_LIST, newline='').read().replace('\r\n', '\n').split('\n')
    want = 'nogl\\%s_stubs.cpp' % name
    if ltcg:
        L = ['// Generated by gen\\gen.py (%s): scalar deleting destructors of LTCG modules (operator' % name,
             '// delete inlined, free through 007f5290 with the pointer in eax: src/ltcg/batch5b.cpp).',
             '// The destructors are stubs in src/ltcg/nogl/%s_stubs.cpp.' % name]
        L += ['#include "../types/gen/%s.h"' % c for c in sorted({f['cls'] for f in ltcg})] + ['']
        for f in sorted(ltcg, key=lambda f: f['address']):
            L.append(mark(f))
        L += ['', '// ---------------------------------------------------------------------------',
              '// Harness: factories reached through volatile pointers; deleting through the vtable.', '']
        for f in sorted(ltcg, key=lambda f: f['address']):
            L.append('static %s *GenNew_%s() { return new %s; }' % (f['cls'], f['vtable'], f['cls']))
            L.append('%s *(*volatile g_%sNew_%s)() = GenNew_%s;' % (f['cls'], name, f['vtable'], f['vtable']))
        L += ['', 'void LTCG_ROOTS_%s_gl()' % name, '{']
        L += ['    delete g_%sNew_%s();' % (name, f['vtable']) for f in sorted(ltcg, key=lambda f: f['address'])]
        L += ['}', '']
        write(gl, '\n'.join(L))
        # destructors called by the LTCG deleting destructors: own (A) or the shared base (A2)
        dt = collections.OrderedDict()
        for f in sorted(ltcg, key=lambda f: f['address']):
            k = f['cls'] if f['template'] == 'A' else f['base']
            dt[k] = f['dtor']
        L = ['// Link stubs for src/ltcg/%s_gl.cpp (generated by gen\\gen.py), compiled WITHOUT /GL' % name,
             '// (src/ltcg/nogl.txt): the destructors the deleting destructors call. Not part of any',
             '// comparison.']
        L += ['#include "../../types/gen/%s.h"' % k for k in dt] + ['', 'volatile int g_%sSink;' % name, '']
        for i, (k, d) in enumerate(dt.items()):
            L.append('%s::~%s() { g_%sSink = %d; }   // %s' % (k, k, name, i + 1, d))
        L.append('')
        write(st, '\n'.join(L))
        if want not in lines:
            while lines and lines[-1] == '':
                lines.pop()
            lines += [want, '']
    else:
        for p in (gl, st):
            if os.path.exists(p):
                os.remove(p)
        lines = [l for l in lines if l != want]
    with open(NOGL_LIST, 'w', newline='\r\n') as f:
        f.write('\n'.join(lines))


def cmd_emit(name):
    model, chunk, _ = load_chunk(name)
    emit(name, model, chunk, final=False)
    print('emitted %d candidates for %s' % (len(chunk), name))


# ---------------------------------------------------------------------------------------
# precheck / finalize

def log_rows(rows):
    new = not os.path.exists(GENLOG)
    with open(GENLOG, 'a', newline='') as f:
        wr = csv.writer(f, lineterminator='\r\n')
        if new:
            wr.writerow(['address', 'template', 'variant', 'result'])
        for r in rows:
            wr.writerow(r)


def cmd_precheck(name):
    import matchcheck, ltcgcheck, match
    cfg = tslib.load_config()
    model, chunk, d = load_chunk(name)
    bdir = cfg['paths']['build_dir']
    obj = os.path.join(bdir, name + '.obj')
    exe = tslib.original_exe()
    rows = list(csv.DictReader(open(os.path.join(DATA, 'status.csv'), newline='')))
    lt = None
    if any(f['module'] == 'ltcg' for f in chunk):
        lt = (ltcgcheck.Image(cfg['paths']['exe'], original=True),
              ltcgcheck.Image(os.path.join(bdir, 'ltcg', 'ltcg.exe')),
              ltcgcheck.read_map(os.path.join(bdir, 'ltcg', 'ltcg.map')))
    logs = []
    for f in chunk:
        va = int(f['address'], 16)
        v = f.get('variant', 0)
        bad = match.size_rule(f['address'], f['size'], rows, exe)
        if bad:
            res = 'size rule: ' + bad.split(':', 1)[-1].strip()[:80]
        elif f['module'] == 'plain':
            st, nd = matchcheck.check(obj, mangled_part(f), va, f['size'], exe, quiet=True)
            res = {'match': 'match', 'near': 'differ: %s bytes' % nd, 'differ': 'differ: %s bytes' % nd,
                   'size': 'size differs', 'error': 'not in object'}[st]
        else:
            r = ltcgcheck.compare(lt[0], lt[1], lt[2], mangled_part(f), va, f['size'])
            res = 'match' if r['ok'] else (r['error'] or 'differ: instruction %d (%s)' % r['first'])
        f['result'] = res
        logs.append([f['address'], f['template'], 'v%d' % (v + 1), res])
        if res != 'match':
            print('%-3s %s %-5s v%d  %s' % (f['template'], f['address'], f['module'], v + 1, res))
    log_rows(logs)
    json.dump(d, open(CHUNKS, 'w'), indent=1)
    n = sum(1 for f in chunk if f['result'] == 'match')
    print('%s: %d of %d match' % (name, n, len(chunk)))


def cmd_finalize(name):
    w = World()
    model, chunk, d = load_chunk(name)
    ok = [f for f in chunk if f.get('result') == 'match']
    # drop headers that no matched function of this chunk needs (Gen classes of the chunk)
    keep_gen = {f['cls'] for f in ok if f['template'] in ('A', 'A2')} | \
               {f['base'] for f in ok if f['template'] == 'A2'}
    for f in chunk:
        for k in (f.get('cls'), f.get('base')):
            if k and k.startswith('Gen_') and k not in keep_gen:
                p = os.path.join(TYPES_GEN, k + '.h')
                if os.path.exists(p):
                    os.remove(p)
    keep_rtti = set()
    for f in ok:
        if f['template'] in ('B', 'C'):
            keep_rtti.update([f['cls']] + w.bases(f['cls']))
    for f in chunk:
        if f['template'] in ('B', 'C'):
            for k in [f['cls']] + w.bases(f['cls']):
                p = os.path.join(TYPES, hdr_name(k) + '.h')
                if k not in keep_rtti and os.path.exists(p) and not used_elsewhere(k, name):
                    os.remove(p)
    failed = {f['address'] for f in chunk if f.get('result') != 'match'}
    emit(name, [f for f in model if f['address'] not in failed], ok, final=True, w=w)
    if not any(f['template'] == 'F' for f in ok) and any(f['template'] == 'F' for f in chunk):
        if os.path.exists(GEN_FN_H):
            os.remove(GEN_FN_H)
    write_genclasses(name, ok)
    print('finalized %s: %d of %d functions with @match lines' % (name, len(ok), len(chunk)))


def used_elsewhere(k, name):
    inc = '%s.h"' % hdr_name(k)
    for d in (os.path.join(ROOT, 'src'), TYPES):
        for fn in os.listdir(d):
            p = os.path.join(d, fn)
            if fn.endswith(('.cpp', '.h')) and fn != name + '.cpp' and fn != hdr_name(k) + '.h':
                if inc in open(p, errors='replace').read():
                    return True
    return False


def write_genclasses(name, ok):
    rows = []
    if os.path.exists(GENCLASSES):
        rows = list(csv.DictReader(open(GENCLASSES, newline='')))
    have = {r['placeholder'] for r in rows}
    for f in ok:
        if f['template'] in ('A', 'A2') and f['cls'] not in have:
            rows.append(dict(placeholder=f['cls'], vtable=f['vtable'], batch=name))
            have.add(f['cls'])
        if f['template'] == 'A2' and f['base'] not in have:
            rows.append(dict(placeholder=f['base'], vtable='', batch=name))
            have.add(f['base'])
    # uncertain: the deleting destructor is not in slot 0 or 1, or listed in UNCERTAIN_SDD
    for r in rows:
        r['uncertain'] = ''
        p = os.path.join(TYPES_GEN, r['placeholder'] + '.h')
        if r['vtable'] and os.path.exists(p):
            m = re.search(r'scalar deleting destructor ([0-9a-f]{8}) \(slot (\d+)\)', open(p).read())
            if m and (int(m.group(2)) >= 2 or m.group(1) in UNCERTAIN_SDD):
                r['uncertain'] = 'yes'
    rows.sort(key=lambda r: r['placeholder'])
    with open(GENCLASSES, 'w', newline='') as f:
        wr = csv.DictWriter(f, ['placeholder', 'vtable', 'batch', 'uncertain'], lineterminator='\r\n')
        wr.writeheader()
        wr.writerows(rows)


if __name__ == '__main__':
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        sys.exit(2)
    if a[0] == 'plan':
        cmd_plan()
    elif a[0] in ('emit', 'precheck', 'finalize'):
        {'emit': cmd_emit, 'precheck': cmd_precheck, 'finalize': cmd_finalize}[a[0]](a[1])
    else:
        print(__doc__)
        sys.exit(2)
