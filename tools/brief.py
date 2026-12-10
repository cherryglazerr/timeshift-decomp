r"""Per-function brief (read-only). Draft in scratch\, to be installed as tools\brief.py.

usage: python tools\brief.py ADDRESS        (runs from any current directory)

Sections (about 150 lines or less per function):
  header   status.csv row; build path (plain / LTCG and why); module by address (the kinds of
           the nearest records within 16 KB) next to the class's deleting-destructor records,
           with a DISAGREE line when they differ (plain neighbours win over an LTCG class
           record); flags of the matched neighbours
  class    RTTI slot or vtable found from .rdata references; bases and headers
  hints    string literals the function references that look like function or class names
  disasm   the original (capstone); calls, imports, globals, vcall slots annotated;
           two columns above 40 instructions
  fields   this-pointer field table (this = ecx on entry, or the register LTCG passes it in):
           offset, width, R/W, type hint, member name from the class headers or "unknown";
           virtual calls with slot numbers (on this and on other objects); for a free
           function (no this, no vtable slot) a field table per pointer argument: stack
           argument n loaded into a register and dereferenced (esp/ebp depth tracked through
           pushes, add/sub esp and calls whose ret N is known)
  globals  absolute addresses: name, width, access, type; string literals. Names come from the
           relocation rows of data/symbols.csv (kinds data and dir32) of matched functions whose
           source names the global (mined once, kept in the cache)
  callees  signature from our matched sources / symbols.csv (undname.exe); for callees without
           one: argument count and cleanup (ret N / add esp), registers set before the call
           (ecx = thiscall, others = LTCG register arguments), registers it reads on entry,
           how the return register is used, its first 8 instructions
  types    linked types: vtables stored, own class and bases, classes of the callees; header,
           matched methods (name, file:line), source of at most 2 of them
  nearest  up to 3 matched functions ranked by shared callees and globals (rarity-weighted),
           shared class or vtable, address distance, with the shape score as a minor term;
           a one-line why each; says so when nothing is related

The register tracking follows forward branches (state saved at each jump, intersected at
joins) but not loops. Writes only the feature cache, brief_cache.json in the folder above
config.ini's build_dir (C:\timeshift-work), never inside the repository.

Imports: the standard library, tslib from the tools folder (its own folder once installed)
and capstone, which tools\dump.py and tools\ltcgcheck.py already use.
"""
import collections, csv, json, math, os, re, struct, subprocess, sys, time

T0 = time.time()
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
# installed: tslib sits next to this file; while the draft lives in scratch\ it is in tools\
sys.path.insert(0, HERE if os.path.exists(os.path.join(HERE, 'tslib.py')) else os.path.join(ROOT, 'tools'))
import tslib  # noqa: E402
import capstone  # noqa: E402

DATA = os.path.join(ROOT, 'data')
CACHE_VERSION = 5
NEIGHBOUR_SPAN = 0x4000        # module by address: recorded functions at most 16 KB away
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def rows(name):
    with open(os.path.join(DATA, name), newline='', encoding='utf-8') as f:
        return list(csv.DictReader(f))


cfg = tslib.load_config()
exe = tslib.original_exe(cfg)
WORK = os.path.dirname(os.path.normpath(cfg['paths']['build_dir']))       # C:\timeshift-work
CACHE = os.path.join(WORK, 'brief_cache.json')
UNDNAME = os.path.join(os.path.dirname(cfg['paths']['vcvars']), 'undname.exe')
status = {r['address']: r for r in rows('status.csv')}
verified = {r['address']: r for r in rows('verified.csv')}
syms = collections.defaultdict(list)
for r in rows('symbols.csv'):
    syms[r['address']].append(r)
classes = {r['class']: r for r in rows('classes.csv') + rows('classes_middleware.csv')}
slot_of = collections.defaultdict(list)
vt_class = {}
for k, r in classes.items():
    if r['vtable']:
        vt_class[int(r['vtable'], 16)] = k
    for i, a in enumerate(r['method_addrs'].split()):
        slot_of[a].append((k, i))
for r in rows('genclasses.csv'):
    if r['vtable']:
        vt_class[int(r['vtable'], 16)] = r['placeholder']
SEC = {s[0]: (s[1], s[1] + s[2]) for s in exe.sections}
RLO, RHI = SEC['.rdata']
RDATA = exe.read(RLO, RHI - RLO)


def in_sec(v, *names):
    return any(SEC[n][0] <= v < SEC[n][1] for n in names if n in SEC)


def is_code(v):
    return 0x401000 <= v < 0xb07000


def rd_dword(v):
    return struct.unpack_from('<I', RDATA, v - RLO)[0] if RLO <= v < RHI - 3 else 0


def insns(va, size):
    out = list(md.disasm(exe.read(va, size), va))
    while out and out[-1].mnemonic in ('int3', 'nop'):
        out.pop()
    return out


def size_of(a):
    r = status.get(a)
    return int(r['size']) if r else 64


# ---------------------------------------------------------------- imports

def imports():
    raw = open(cfg['paths']['exe'], 'rb').read()
    pe = struct.unpack_from('<I', raw, 0x3c)[0]
    nsec = struct.unpack_from('<H', raw, pe + 6)[0]
    opt = pe + 24
    base = struct.unpack_from('<I', raw, opt + 28)[0]
    imp_rva = struct.unpack_from('<I', raw, opt + 104)[0]
    sh = opt + struct.unpack_from('<H', raw, pe + 20)[0]
    secs = []
    for i in range(nsec):
        vsz, va, sz, ptr = struct.unpack_from('<IIII', raw, sh + 40 * i + 8)
        secs.append((va, max(vsz, sz), ptr))

    def off(rva):
        for va, sz, ptr in secs:
            if va <= rva < va + sz:
                return rva - va + ptr

    def cstr(o):
        return raw[o:raw.index(b'\0', o)].decode('latin-1')
    out, d = {}, off(imp_rva)
    while d is not None:
        oft, _, _, name, ft = struct.unpack_from('<IIIII', raw, d)
        if not ft:
            break
        dll = cstr(off(name)).lower().replace('.dll', '')
        t, i = off(oft or ft), 0
        while True:
            v = struct.unpack_from('<I', raw, t + 4 * i)[0]
            if not v:
                break
            out[base + ft + 4 * i] = '%s!%s' % (dll, ('#%d' % (v & 0xffff)) if v & 0x80000000 else cstr(off(v) + 2))
            i += 1
        d += 20
    return out


IMPORTS = imports()


def thunk_import(t):
    f = insns(t, 6)
    if f and f[0].mnemonic == 'jmp':
        m = re.search(r'dword ptr \[0x([0-9a-f]+)\]', f[0].op_str)
        if m and int(m.group(1), 16) in IMPORTS:
            return IMPORTS[int(m.group(1), 16)]
    return None


# ---------------------------------------------------------------- operands

REG32 = {}
for r32, parts in (('eax', 'al ah ax'), ('ecx', 'cl ch cx'), ('edx', 'dl dh dx'), ('ebx', 'bl bh bx'),
                   ('esi', 'si'), ('edi', 'di'), ('ebp', 'bp'), ('esp', 'sp')):
    REG32[r32] = r32
    for p_ in parts.split():
        REG32[p_] = r32
WIDTH = {'byte': 1, 'word': 2, 'dword': 4, 'qword': 8, 'xmmword': 16, 'tbyte': 10}
FLOAT_OPS = re.compile(r'^(movss|addss|subss|mulss|divss|comiss|ucomiss|minss|maxss|sqrtss|cvtss2sd|'
                       r'f(ld|stp?|add|sub|subr|mul|div|divr|com|comp|ucom|ucomp))$')
WRITE_FIRST = re.compile(r'^(mov|movss|movsd|movaps|movups|movzx|movsx|movd|lea|pop|set\w+|cmov\w+|xchg|cvt\w+|bsf|bsr)$')
RMW = re.compile(r'^(add|sub|and|or|xor|inc|dec|neg|not|shl|shr|sar|sal|rol|ror|adc|sbb|imul)$')
MEM_RX = re.compile(r'(byte|word|dword|qword|xmmword|tbyte) ptr (?:[a-z]s:)?\[([^\]]+)\]')


def ops(i):
    return [o.strip() for o in i.op_str.split(',')] if i.op_str else []


def parse_mem(o):
    """(width, base reg, index reg, displacement) or None."""
    m = MEM_RX.search(o)
    if not m:
        return None
    base = index = None
    disp = 0
    for sign, term in re.findall(r'([+-]?)\s*([^+-]+)', m.group(2).replace(' ', '')):
        t = term.strip()
        if '*' in t:
            index = REG32.get(t.split('*')[0])
        elif t in REG32:
            if base is None:
                base = REG32[t]
            else:
                index = REG32[t]
        else:
            v = int(t, 0)
            disp += -v if sign == '-' else v
    return WIDTH[m.group(1)], base, index, disp


def access(i, k):
    """'R', 'W' or 'RW' for operand k of instruction i."""
    m = i.mnemonic
    if m in ('fstp', 'fst', 'fistp', 'fist', 'fnstcw', 'fstcw'):
        return 'W'
    if k == 0 and len(ops(i)) > 1:
        if m in ('cmp', 'test', 'comiss', 'ucomiss', 'bt'):
            return 'R'
        if RMW.match(m):
            return 'RW'
        if WRITE_FIRST.match(m):
            return 'W'
    if k == 0 and len(ops(i)) == 1 and (RMW.match(m) or m.startswith('set') or m == 'pop'):
        return 'RW' if RMW.match(m) else 'W'
    return 'R'


def type_hint(i, width):
    if FLOAT_OPS.match(i.mnemonic):
        return {4: 'float', 8: 'double', 10: 'long double'}.get(width, 'float')
    if i.mnemonic in ('movsx',):
        return {1: 'signed char', 2: 'short'}.get(width, 'int')
    return {1: 'char/bool', 2: 'short', 4: 'int/ptr', 8: 'int64', 16: '__m128'}.get(width, '?')


def regs_written(i):
    o = ops(i)
    out = set()
    if i.mnemonic in ('call',):
        return {'eax', 'ecx', 'edx'}
    if o and o[0] in REG32 and access(i, 0) != 'R':
        out.add(REG32[o[0]])
    if i.mnemonic in ('cdq',):
        out.add('edx')
    if i.mnemonic in ('mul', 'div', 'idiv') or (i.mnemonic == 'imul' and len(o) == 1):
        out |= {'eax', 'edx'}
    return out


def regs_read(i):
    out = set()
    o = ops(i)
    for k, x in enumerate(o):
        mm = parse_mem(x)
        if mm:
            out |= {r for r in mm[1:3] if r}
        elif x in REG32 and (k > 0 or access(i, 0) != 'W'):
            out.add(REG32[x])
    if i.mnemonic in ('xor', 'sub', 'sbb') and len(o) == 2 and o[0] == o[1] and i.mnemonic != 'sbb':
        out.discard(REG32.get(o[0]))               # xor r,r / sub r,r: a constant
    if len(o) == 2 and o[0] in REG32 and ((i.mnemonic == 'or' and o[1] in ('0xffffffff', '-1')) or
                                         (i.mnemonic == 'and' and o[1] == '0')):
        out.discard(REG32[o[0]])                   # or r,-1 / and r,0: a constant
    if i.mnemonic == 'imul' and len(o) == 3 and o[0] in REG32 and o[0] not in o[1]:
        out.discard(REG32[o[0]])                   # imul r, r/m, imm writes r only
    return out


def entry_reads(ins):
    """Registers read before their first write, scanning the whole function in address order
    (not stopping at jumps or calls; a call writes eax/ecx/edx). A push of a register that the
    function pops again is a save, and a leading push ecx reserves a stack slot."""
    popped = {ops(i)[0] for i in ins if i.mnemonic == 'pop' and ops(i)}
    written, out = set(), []
    for k, i in enumerate(ins):
        if i.mnemonic == 'push' and ops(i) and ops(i)[0] in popped and ops(i)[0] in REG32:
            continue
        if k == 0 and i.mnemonic == 'push' and i.op_str == 'ecx':
            continue
        for r in sorted(regs_read(i)):
            if r not in written and r not in out and r not in ('esp',):
                out.append(r)
        written |= regs_written(i)
        if len(written | set(out)) >= 7:
            break
    return out


def regs_set_before(ins, k):
    """Registers written in the straight-line run before instruction k and still live at it
    (not consumed by a push in between)."""
    setr, consumed = set(), set()
    for j in range(k - 1, max(-1, k - 10), -1):
        pj = ins[j]
        if pj.mnemonic in ('call', 'ret') or pj.mnemonic.startswith('j'):
            break
        for rr in regs_written(pj):
            if rr in ('eax', 'ecx', 'edx', 'ebx', 'esi', 'edi') and rr not in consumed:
                setr.add(rr)
        if pj.mnemonic == 'push':
            consumed |= regs_read(pj)
    return setr


# ---------------------------------------------------------------- names

def undname_all(names):
    names = sorted({n for n in names if n and n.startswith('?')})
    out = {}
    for k in range(0, len(names), 150):
        p = subprocess.run([UNDNAME] + names[k:k + 150], capture_output=True, text=True)
        cur = None
        for line in p.stdout.splitlines():
            m = re.match(r'Undecoration of :- "(.*)"', line)
            if m:
                cur = m.group(1)
            m = re.match(r'is :- "(.*)"', line)
            if m and cur:
                out[cur] = re.sub(r'\s+', ' ', m.group(1)).strip()
    return out


def symbol_of(a):
    r = verified.get(a)
    if r:
        full = [s['symbol'] for s in syms.get(a, []) if s['function'] == a and s['symbol'].startswith(r['symbol'])]
        return (full[0] if full else r['symbol']), 'matched %s' % r['source']
    for s in syms.get(a, []):
        if s['symbol'] and s['kind'] not in ('data', 'dir32'):
            return s['symbol'], 'symbols.csv'
    return None, None


def var_ident(m):
    """Source identifier of a variable symbol: ?g_x@@3... -> g_x, ?x@Cls@@2... -> x, _g_x -> g_x."""
    if m.startswith('?'):
        return m[1:].split('@')[0]
    return m[1:] if m.startswith('_') else m


def mine_global_names():
    """address -> (symbol, matched function), from the relocation rows of matched functions in
    data/symbols.csv: every data row (as before), plus dir32 rows whose variable identifier
    appears in that function's source file (compiler-generated literal names exempt)."""
    texts, out, rejected = {}, {}, set()
    for a, lst in syms.items():
        for s in lst:
            if s['kind'] not in ('data', 'dir32') or s['symbol'].startswith('__imp_'):
                continue
            fn = s['function']
            if fn not in verified or a in out:
                continue
            src = verified[fn]['source']
            if src not in texts:
                try:
                    texts[src] = open(os.path.join(ROOT, src), encoding='utf-8', errors='replace').read()
                except OSError:
                    texts[src] = ''
            ident = var_ident(s['symbol'])
            generated = s['symbol'].startswith(('??_C@', '__real@', '__xmm@', '??_7', '??_R'))
            if s['kind'] == 'data' or generated or (ident and re.search(r'\b%s\b' % re.escape(ident), texts[src])):
                out[a] = (s['symbol'], fn)
                rejected.discard(a)
            else:
                rejected.add(a)
    return out, rejected


GNAMES, GREJECTED = mine_global_names()


def data_symbol(a):
    g = GNAMES.get(a)
    if g:
        return g[0]


# What is known about a global beyond its symbol (shown wherever the global is named).
GLOBAL_NOTES = {
    '0107f838': 'the d3dDRIVER object (ShaderRenderer view): device at +0x88c, D3DCAPS9 at +0x70c',
}
GLOBAL_SHORT = {'0107f838': 'd3dDRIVER'}
_named = sorted(int(x, 16) for x in GNAMES)
GROUP_SPAN = 0x10


def glob_base(g):
    """(base address, offset): an unnamed address up to 16 bytes above a named global is a
    member of it (g_baseDir+4, +8); otherwise the address itself."""
    import bisect
    if '%08x' % g in GNAMES:
        return g, 0
    k = bisect.bisect_left(_named, g) - 1
    if k >= 0 and 0 < g - _named[k] < GROUP_SPAN:
        return _named[k], g - _named[k]
    return g, 0


def glob_label(g, und=None):
    """Short name of a global for annotations: g_x, g_x+8, g_renderer(d3dDRIVER), or None."""
    b, off = glob_base(g)
    n = data_symbol('%08x' % b)
    if not n:
        return None
    nm = var_ident(n)
    if n.startswith('__real@'):
        nm = var_name(n, und or {}).split(' :')[0]
    if '%08x' % b in GLOBAL_SHORT:
        nm += '(%s)' % GLOBAL_SHORT['%08x' % b]
    return nm + ('+%d' % off if off else '')
    return None


def scope_of(m):
    """Class scope from a mangled name (no templates)."""
    if not m or not m.startswith('?') or '?$' in m:
        return None
    if m.startswith(('??_G', '??_E')):
        body = m[4:]
    elif m.startswith(('??0', '??1')):
        body = m[3:]
    elif m.startswith('??'):
        return None
    else:
        body = m[1:].partition('@')[2]
    parts = body.split('@@')[0].split('@')
    return '::'.join(reversed(parts)) if parts and parts[0] else None


def short_name(m, und):
    u = und.get(m, m) if m else ''
    mm = re.search(r"([\w:~<>]+::`[^']+'|[\w:~<>]+)\(", u)
    return mm.group(1) if mm else u


def var_name(m, und):
    """'name : type' for a data symbol."""
    if m and m.startswith('__real@'):
        h = m[7:]
        v = struct.unpack('<f' if len(h) == 8 else '<d', bytes.fromhex(h)[::-1])[0]
        return '%s : %s constant' % ('%.7g' % v, 'float' if len(h) == 8 else 'double')
    u = und.get(m, m) if m else ''
    mm = re.match(r'^(.*?)\s*([\w:]+)$', u)
    if mm and mm.group(1):
        t = re.sub(r'\b(class|struct|union|enum)\s+', '', mm.group(1)).replace(' *', '*')
        return '%s : %s' % (mm.group(2), t)
    return u


def header_of(k):
    for p_ in ('src/types/gen/%s.h' % k, 'src/types/%s.h' % k.replace('::', '_')):
        if os.path.exists(os.path.join(ROOT, p_)):
            txt = open(os.path.join(ROOT, p_), errors='replace').read()
            return p_, 'generated' if txt.startswith('// Generated') else 'hand-written'
    return None, None


def bases_of(k):
    r = classes.get(k)
    return [b for b in r['bases'].split(';') if b] if r else []


def header_members(k):
    """offset -> (name, width or None) from the headers of k and its bases (// +0xNN comments)."""
    out = {}
    for c in [k] + class_bases(k):
        p_, _ = header_of(c)
        if not p_:
            continue
        for line in open(os.path.join(ROOT, p_), errors='replace'):
            m = re.match(r'^\s*([\w:<>\s\*]+?)\s*\b(\w+)\s*(\[[^\]]*\])?\s*;\s*//\s*\+0x([0-9a-f]+)', line)
            if m and 'virtual' not in m.group(1):
                off = int(m.group(4), 16)
                if m.group(3):
                    out.setdefault(off, (m.group(2) + '[]', None))
                else:
                    out.setdefault(off, (m.group(2), None))
    return out


# ---------------------------------------------------------------- analysis of one function

def owner_slots(a):
    """[(class or None, slot, vtable)] for every vtable that holds the function: RTTI slots,
    then .rdata references walked back to a known vtable start (RTTI or data/genclasses.csv);
    an unknown start is the first slot of the run of code pointers (class None)."""
    va = int(a, 16)
    out = []
    for k, i in slot_of.get(a, []):
        out.append((k, i, int(classes[k]['vtable'], 16) if classes[k]['vtable'] else None))
    pk = struct.pack('<I', va)
    for m in re.finditer(re.escape(pk), RDATA):
        if m.start() % 4:
            continue
        ref = RLO + m.start()
        q = ref
        while q not in vt_class and is_code(rd_dword(q - 4)):
            q -= 4
        k = vt_class.get(q)
        if not any(o[2] == q for o in out):
            out.append((k, (ref - q) // 4, q))
    return out


def owner_classes(a):
    return [k for k, i, v in owner_slots(a) if k]


_gen_base = {}


def class_bases(k):
    """Bases of an RTTI class (classes.csv) or of a Gen_ placeholder (its header)."""
    if k in classes:
        return bases_of(k)
    if k not in _gen_base:
        chain, c = [], k
        while c and c.startswith('Gen_'):
            p_ = os.path.join(ROOT, 'src', 'types', 'gen', c + '.h')
            m = re.search(r'struct\s+%s\s*:\s*(?:public\s+)?(\w+)' % c, open(p_).read()) if os.path.exists(p_) else None
            c = m.group(1) if m else None
            if c:
                chain.append(c)
        _gen_base[k] = chain
    return _gen_base[k]


def declaring_class(owners):
    """The class that declares an inherited slot: the owner none of whose bases is also an
    owner; with several such roots, their nearest common base (or None)."""
    names = set(owners)
    roots = [k for k in owners if not (set(class_bases(k)) & names)]
    roots = list(dict.fromkeys(roots))
    if len(roots) <= 1:
        return roots[0] if roots else None, roots
    chains = [class_bases(k) for k in roots]
    for c in chains[0]:
        if all(c in ch for ch in chains[1:]):
            return c, roots
    return None, roots


SDD_KIND = {}                                   # class -> [(sdd address, record kind)]
for _a, _r in verified.items():
    if _r['symbol'].startswith('??_G'):
        _parts = _r['symbol'][4:].split('@@')[0].split('@')
        SDD_KIND.setdefault('::'.join(reversed(_parts)), []).append((_a, _r['kind']))


def module_kinds(k):
    """Recorded deleting destructors of k, or of the classes derived from it."""
    own = SDD_KIND.get(k, [])
    if own:
        return own, 'own'
    derived = [(a_, kd) for c, lst in SDD_KIND.items() for a_, kd in lst if k in class_bases(c)]
    return derived, 'derived'


_POP = {}


def callee_pop(t):
    """Bytes a direct callee pops with ret N (0 for a plain ret), or None when unknown."""
    if t not in _POP:
        n = None
        if status.get(t) and not thunk_import(int(t, 16)):
            for i in insns(int(t, 16), size_of(t)):
                if i.mnemonic == 'ret':
                    n = int(i.op_str, 0) if i.op_str else 0
                    break
        _POP[t] = n
    return _POP[t]


def stack_arg(val, b, d):
    """Argument index n for [esp + d] / [ebp + d] under the tracked stack state, or None.
    val['#d'] = bytes below the entry esp; val['#ebp'] = that depth when ebp was set to esp.
    Argument n lives at entry esp + 4 + 4n."""
    if b == 'esp' and val.get('#d') is not None:
        off = d - val['#d'] - 4
    elif b == 'ebp' and val.get('#ebp') is not None:
        off = d - val['#ebp'] - 4
    else:
        return None
    return off // 4 if off >= 0 and off % 4 == 0 else None


def track_esp(i, val, nxt):
    """Update the stack depth after instruction i (nxt = the next instruction or None)."""
    m, o = i.mnemonic, ops(i)
    d = val.get('#d')
    if m == 'mov' and o == ['ebp', 'esp']:
        if d is None:
            val.pop('#ebp', None)
        else:
            val['#ebp'] = d
        return
    if 'ebp' in regs_written(i) or (m == 'pop' and o == ['ebp']):
        val.pop('#ebp', None)
    if d is None:
        if m == 'mov' and o == ['esp', 'ebp'] and val.get('#ebp') is not None:
            val['#d'] = val['#ebp']
        return
    if m == 'push':
        d += 4
    elif m == 'pop':
        d -= 4
    elif m in ('sub', 'add') and len(o) == 2 and o[0] == 'esp' and re.fullmatch(r'0x[0-9a-f]+|\d+', o[1]):
        d += int(o[1], 0) * (1 if m == 'sub' else -1)
    elif m == 'call':
        t = '%08x' % int(i.op_str, 16) if re.fullmatch(r'0x[0-9a-f]+', i.op_str) else None
        n = callee_pop(t) if t else None
        if n is None:
            d = None                               # indirect call or unknown callee
        else:
            d -= n
    elif o and o[0] == 'esp' and m not in ('cmp', 'test'):
        d = None                                   # and esp,-8 / mov esp,X / lea esp,[...]
    if d is None:
        val.pop('#d', None)
    else:
        val['#d'] = d


def analyse(a, this_regs, track_args=False):
    """Linear register tracking. Returns dict of facts. With track_args, stack arguments
    loaded into registers and dereferenced give args: n -> {offset -> field facts}."""
    va, size = int(a, 16), size_of(a)
    ins = insns(va, size)
    val = {r: ('this', r) for r in this_regs}
    if track_args:
        val['#d'] = 0
    args = collections.OrderedDict()           # arg n -> OrderedDict(off -> field facts)
    fields = collections.OrderedDict()         # off -> {w, acc set, types, base}
    vcalls, glob, calls, notes = [], collections.OrderedDict(), [], {}
    vtables = []
    saved = {}                                  # jump target -> register state at the jump
    prev_stop = False
    for idx, i in enumerate(ins):
        o = ops(i)
        # forward branch states: after ret/jmp resume from the state saved at the jump here;
        # at a join keep only the values every path agrees on (no back edges)
        if i.address in saved:
            st = saved.pop(i.address)
            val = st if prev_stop else {r: v for r, v in val.items() if st.get(r) == v}
        elif prev_stop:
            val = {}
        if i.mnemonic.startswith('j') and re.fullmatch(r'0x[0-9a-f]+', i.op_str):
            t = int(i.op_str, 16)
            if t > i.address and va <= t < va + size:
                old = saved.get(t)
                saved[t] = dict(val) if old is None else {r: v for r, v in val.items() if old.get(r) == v}
        prev_stop = i.mnemonic in ('ret', 'jmp')
        # memory operands
        for k, x in enumerate(o):
            mm = parse_mem(x)
            if not mm:
                continue
            w, b, ix, d = mm
            acc = access(i, k)
            if b is None and ix is None and d:
                if d in IMPORTS:
                    notes[i.address] = IMPORTS[d]
                    continue
                g = glob.setdefault(d, dict(w=w, acc=set(), types=set(), idx=set()))
                g['acc'].add(acc)
                g['types'].add(type_hint(i, w))
            elif d and in_sec(d, '.data', '.rdata', 'CONST') and \
                    (b is None or val.get(b, ('',))[0] != 'this'):
                # a global table indexed by a register: [reg + table], [reg*n + table]
                g = glob.setdefault(d, dict(w=w, acc=set(), types=set(), idx=set()))
                g['w'] = g['w'] or w
                g['acc'].add(acc)
                g['types'].add(type_hint(i, w))
                g['idx'].add(ix or b)
            elif b and val.get(b, ('',))[0] in ('this', 'arg'):
                tbl = fields if val[b][0] == 'this' else args.setdefault(val[b][1], collections.OrderedDict())
                f = tbl.setdefault(d, dict(w=set(), acc=set(), types=set(),
                                           reg=val[b][1] if val[b][0] == 'this' else b, idx=set()))
                f['w'].add(w)
                f['acc'].add(acc)
                f['types'].add(type_hint(i, w))
                if ix:
                    f['idx'].add(ix)                # this->member[i]
        # this + X taken as an address: lea r, [this + X] or add/sub on a copy of this
        if len(o) == 2 and o[0] in REG32 and val.get(REG32[o[0]], ('',))[0] == 'this' and \
                i.mnemonic in ('add', 'sub') and re.fullmatch(r'0x[0-9a-f]+|\d+', o[1]):
            d = int(o[1], 0) * (1 if i.mnemonic == 'add' else -1)
            fx = fields.setdefault(d, dict(w=set(), acc=set(), types=set(), reg=val[REG32[o[0]]][1], idx=set()))
            fx['acc'].add('A')
        if i.mnemonic == 'lea' and len(o) == 2 and not re.fullmatch(r'(\w+), \[\1\]', i.op_str):
            # (lea r, [r] is an npad filler, not an address taken)
            mm = parse_mem(o[1].replace('[', 'dword ptr [', 1)) if 'ptr' not in o[1] else parse_mem(o[1])
            if mm and mm[1] and val.get(mm[1], ('',))[0] == 'this' and mm[2] is None:
                fx = fields.setdefault(mm[3], dict(w=set(), acc=set(), types=set(), reg=val[mm[1]][1], idx=set()))
                fx['acc'].add('A')
            elif mm and mm[1] and val.get(mm[1], ('',))[0] == 'arg' and mm[2] is None:
                fx = args.setdefault(val[mm[1]][1], collections.OrderedDict()).setdefault(
                    mm[3], dict(w=set(), acc=set(), types=set(), reg=mm[1], idx=set()))
                fx['acc'].add('A')
        # immediates: globals by address, vtables stored, strings
        for k, x in enumerate(o):
            if re.fullmatch(r'0x[0-9a-f]{6,8}', x) and i.mnemonic not in ('call', 'jmp') and not i.mnemonic.startswith('j'):
                v = int(x, 16)
                if v in vt_class or (in_sec(v, '.rdata') and is_code(rd_dword(v)) and i.mnemonic == 'mov' and k == 1):
                    vtables.append(v)
                    notes[i.address] = 'vtable %s' % vt_class.get(v, '(class unknown)')
                elif in_sec(v, '.rdata', '.data', 'CONST'):
                    g = glob.setdefault(v, dict(w=0, acc=set(), types=set(), idx=set()))
                    g['acc'].add('addr')
        # calls
        if i.mnemonic in ('call', 'jmp') and re.fullmatch(r'0x[0-9a-f]+', i.op_str):
            t = int(i.op_str, 16)
            if not va <= t < va + size:
                calls.append((idx, '%08x' % t, i.mnemonic))
        tgt = None
        if i.mnemonic in ('call', 'jmp') and o:
            if o[0] in REG32 and val.get(REG32[o[0]], ('',))[0] == 'slot':
                tgt = val[REG32[o[0]]]
            mm = parse_mem(o[0])
            if mm and mm[1] and val.get(mm[1], ('',))[0] == 'vptr':
                tgt = ('slot', val[mm[1]][1], mm[3] // 4)
        if tgt:
            vcalls.append((tgt[1], tgt[2], i.address))
            notes[i.address] = 'vcall slot %d on %s' % (tgt[2], describe(tgt[1]))
        # register values
        newv = None
        if i.mnemonic == 'mov' and len(o) == 2 and o[0] in REG32 and o[0] == REG32[o[0]]:
            src = o[1]
            if src in REG32 and src == REG32[src]:
                newv = val.get(src)
            else:
                mm = parse_mem(src)
                if mm and mm[0] == 4 and mm[2] is None:
                    w, b, ix, d = mm
                    n_arg = stack_arg(val, b, d) if track_args else None
                    if b is None:
                        newv = ('obj', 'g:%08x' % d)
                    elif n_arg is not None:
                        newv = ('arg', n_arg)
                    elif b in val:
                        bv = val[b]
                        if bv[0] in ('this', 'obj', 'arg') and d == 0:
                            newv = ('vptr', bv)
                        elif bv[0] == 'vptr':
                            newv = ('slot', bv[1], d // 4)
                        elif bv[0] in ('this', 'obj', 'arg'):
                            newv = ('obj', '%s+0x%x' % (describe(bv), d))
        for r in regs_written(i):
            val.pop(r, None)
        if newv and o[0] in REG32:
            val[REG32[o[0]]] = newv
        if track_args:
            track_esp(i, val, ins[idx + 1] if idx + 1 < len(ins) else None)
    return dict(ins=ins, fields=fields, vcalls=vcalls, glob=glob, calls=calls, notes=notes, vtables=vtables,
                args=args)


def describe(v):
    if isinstance(v, tuple):
        if v[0] == 'this':
            return 'this'
        if v[0] == 'arg':
            return 'arg%d' % v[1]
        if v[0] == 'obj':
            return describe(v[1])
        if v[0] == 'vptr':
            return describe(v[1])
        return str(v)
    if isinstance(v, str) and v.startswith('g:'):
        return glob_label(int(v[2:], 16)) or '[%s]' % v[2:]
    return str(v)


def shape_token(i):
    m = i.mnemonic
    if m in ('call', 'jmp'):
        o = i.op_str
        if re.fullmatch(r'0x[0-9a-f]+', o):
            return m + ':d'
        return m + (':imp' if 'ptr [0x' in o else ':v' if '[' in o else ':r')
    if m.startswith('j'):
        return 'jcc'
    ks = []
    for x in ops(i):
        mm = parse_mem(x)
        if mm:
            ks.append('S' if mm[1] in ('esp', 'ebp') else 'G' if mm[1] is None else 'M')
        elif x in REG32:
            ks.append('r8' if len(x) == 2 and x[1] in 'lh' else 'r')
        elif x.startswith(('xmm', 'st')):
            ks.append('f')
        else:
            ks.append('I')
    return m + '(' + ','.join(ks) + ')'


def grams(toks):
    return collections.Counter('|'.join(toks[k:k + 3]) for k in range(max(1, len(toks) - 2)))


def wjaccard(a, b):
    keys = set(a) | set(b)
    mx = sum(max(a.get(k, 0), b.get(k, 0)) for k in keys)
    return sum(min(a.get(k, 0), b.get(k, 0)) for k in keys) / mx if mx else 0.0


def features_of(a):
    f = analyse(a, ['ecx'])
    return dict(callees=sorted({t for _, t, _ in f['calls']}), globs=sorted('%08x' % g for g in f['glob']),
                vt=sorted('%08x' % v for v in f['vtables']), grams=grams([shape_token(i) for i in f['ins']]),
                n=len(f['ins']))


def matched_features():
    st = os.stat(os.path.join(DATA, 'verified.csv'))
    s2 = os.stat(os.path.join(DATA, 'symbols.csv'))
    key = '%d-%d-%d-%d' % (CACHE_VERSION, st.st_size, int(st.st_mtime), int(s2.st_mtime))
    os.makedirs(WORK, exist_ok=True)
    if os.path.exists(CACHE):
        c = json.load(open(CACHE))
        if c.get('key') == key:
            return c['feat']
    feat = {a: features_of(a) for a in verified}
    und = undname_all([symbol_of(a)[0] for a in verified])
    for a, f in feat.items():
        cl = owner_classes(a)
        sc = scope_of(symbol_of(a)[0])
        if sc and sc not in cl:
            cl.append(sc)
        f['classes'] = cl
        f['name'] = short_name(symbol_of(a)[0], und)
    json.dump(dict(key=key, feat=feat), open(CACHE, 'w'))
    return feat


# ---------------------------------------------------------------- brief

def brief(addr):
    a = addr.lower().replace('0x', '').zfill(8)
    va = int(a, 16)
    r = status.get(a)
    if not r:
        print('%s: not in data/status.csv' % a)
        return
    out = []
    p = out.append
    sign = r['ltcg_suspect']
    ins0 = insns(va, int(r['size']))
    ereads = [x for x in entry_reads(ins0) if x not in ('ebp',)]
    sign_regs = [{'unaff_ESI': 'esi', 'unaff_EDI': 'edi', 'unaff_EBX': 'ebx', 'in_EAX': 'eax', 'in_EDX': 'edx'}[s]
                 for s in sign.split('+') if s in ('unaff_ESI', 'unaff_EDI', 'unaff_EBX', 'in_EAX', 'in_EDX')]
    this_regs = ['ecx'] if 'ecx' in ereads else []
    this_regs += [x for x in sign_regs if x in ereads and x not in this_regs]
    slots_ = owner_slots(a)
    free_fn = not this_regs and not slots_          # no this: stack arguments get field tables
    f = analyse(a, this_regs, track_args=free_fn)
    ins, notes = f['ins'], f['notes']
    feat = matched_features()
    cl_all = [k for k, i, v in slots_ if k]
    decl, roots = declaring_class(cl_all)
    # the declaring class first (its chain names the members); the other owners after it
    cl_own = ([decl] if decl else []) + [k for k in cl_all if k != decl]

    # callee names
    callee_list = list(collections.OrderedDict((t, m) for _, t, m in f['calls']).items())
    mangled = [symbol_of(t)[0] for t, _ in callee_list] + \
        [data_symbol('%08x' % glob_base(g)[0]) for g in f['glob']]
    und = undname_all(mangled)
    for idx, t, m in f['calls']:
        s = symbol_of(t)[0]
        ti = thunk_import(int(t, 16))
        notes[ins[idx].address] = ('thunk ' + ti) if ti else (short_name(s, und) if s else
                                                             (status.get(t, {}).get('name') or ''))
    for i in ins:
        for x in ops(i):
            mm = parse_mem(x)
            g = mm[3] if mm and mm[1] is None and mm[2] is None else None
            if g is None and re.fullmatch(r'0x[0-9a-f]{6,8}', x) and not i.mnemonic.startswith(('j', 'call')):
                g = int(x, 16)
            if g is None and mm and mm[3] and in_sec(mm[3], '.data', '.rdata', 'CONST'):
                g = mm[3]                           # indexed table
            if g is not None and i.address not in notes:
                lb = glob_label(g, und)
                if lb:
                    notes[i.address] = lb

    # ---- header + build path
    p('=== %s  %s  %d bytes  %s  %s' % (a, r['name'] or r['ghidra_name'], int(r['size']), r['region'], r['status']))
    reasons = []
    if sign:
        reasons.append('Ghidra signs ' + sign)
    odd = [x for x in ereads if x not in ('ecx',)]
    fastcall = odd == ['edx'] and 'ecx' in ereads
    if odd and not fastcall:
        reasons.append('reads %s on entry' % '/'.join(odd))
    for k, i in enumerate(ins):
        if i.op_str == '0x7f5290' and k and re.match(r'mov eax, ', '%s %s' % (ins[k - 1].mnemonic, ins[k - 1].op_str)):
            reasons.append('frees through 007f5290 with eax (operator delete inlined)')
            break
    if any(i.mnemonic == 'and' and i.op_str == 'esp, 0xfffffff8' for i in ins):
        reasons.append('and esp,-8 frame')
    # callees that take arguments in registers other than ecx (LTCG custom conventions)
    for idx, t, how in f['calls']:
        if thunk_import(int(t, 16)) or t in ('007f5290', '007f4eb0') or                 status.get(t, {}).get('region') != 'saber':
            continue                                # imports, allocator, CRT/middleware assembly
        cr = [x for x in entry_reads(insns(int(t, 16), size_of(t))) if x not in ('esp', 'ebp', 'ecx')]
        regargs = sorted(set(cr) & regs_set_before(ins, idx))
        if regargs:
            reasons.append('calls %s with %s set (it reads them on entry: LTCG register arguments)'
                           % (t, '/'.join(regargs)))
    # the module by address: the nearest recorded functions within NEIGHBOUR_SPAN bytes
    near = sorted((b for b in verified if b != a and abs(int(b, 16) - va) <= NEIGHBOUR_SPAN),
                  key=lambda b: abs(int(b, 16) - va))[:3]
    near_kinds = collections.Counter(verified[b]['kind'] for b in near)
    by_addr = ('plain' if near and set(near_kinds) == {'obj'} else
               'LTCG' if near and set(near_kinds) == {'ltcg'} else 'mixed' if near else None)
    addrinfo = ('%s (%s)' % (by_addr, ', '.join('%s %s' % (b, 'obj' if verified[b]['kind'] == 'obj' else 'ltcg')
                                                for b in near)) if near else '')
    # the module of the class: its recorded deleting destructor (or those of derived classes)
    modinfo = ''
    by_class = None
    if decl:
        lst, whose = module_kinds(decl)
        kinds = collections.Counter(kd for _, kd in lst)
        if lst:
            modinfo = '%s deleting destructor%s: %s' % (
                'its' if whose == 'own' else 'derived classes\'', '' if len(lst) == 1 else 's',
                ', '.join('%d %s' % (n, kd) for kd, n in sorted(kinds.items())))
            by_class = 'LTCG' if kinds.get('ltcg') and not kinds.get('obj') else \
                'plain' if kinds.get('obj') and not kinds.get('ltcg') else None
            # address evidence (plain neighbours) wins over the class record (batch18: 00988a40)
            if by_class == 'LTCG' and by_addr != 'plain':
                reasons.append('class %s: %s record (LTCG module)' % (decl, '/'.join(a_ for a_, _ in lst[:2])))
    conflict = by_class and by_addr in ('plain', 'LTCG') and by_class != by_addr
    lt = bool(reasons)
    no_calls = not f['calls'] or all(thunk_import(int(t, 16)) for _, t, _ in f['calls'])
    p('build: %s (%s)' % ('LTCG: src/ltcg/*_gl.cpp, callees modelled in /GL or nogl files' if lt else 'plain obj',
                          '; '.join(reasons) if reasons else 'no LTCG signs; standard entry'))
    if lt and no_calls and not sign and not odd:
        p('       no direct calls and a standard entry: a plain build should give the same bytes')
    if fastcall:
        p('       reads ecx and edx on entry: __fastcall (standard) or an LTCG register convention')
    if modinfo:
        p('module: ' + modinfo)
    if addrinfo:
        p('module by address: ' + addrinfo)
    if conflict:
        p('       DISAGREE: by address %s, by class %s (%s); %s' % (
            by_addr, by_class, decl,
            'the plain neighbours win: try a plain build first' if by_addr == 'plain' else
            'build verdict unchanged (neighbours decide only when they are plain)'))
    nb = sorted((b for b in verified if b != a), key=lambda b: abs(int(b, 16) - va))[:3]
    common = '/c /EHsc /MT '
    p('neighbour flags: ' + '; '.join('%s %+#x %s %s' % (b, int(b, 16) - va, verified[b]['kind'],
                                                       verified[b]['flags'].replace('/c ', '').replace(' /EHsc /MT', '')
                                                       .replace(' | link /LTCG /OPT:NOREF /OPT:NOICF', ' +LTCG link'))
                                      for b in nb))

    # ---- class: the declaring class with its slot, then the vtables that inherit it
    slot_txt = lambda k: ', '.join('slot %d' % i for c, i, v in slots_ if c == k) or 'slot ?'
    if decl:
        h, hk = header_of(decl)
        if decl in cl_all:
            why = '' if len(roots) <= 1 and set(cl_all) == {decl} else ' (declares the slot)'
            where = slot_txt(decl)
        else:
            sl = sorted({i for c, i, v in slots_ if c in roots})
            why = ' (common base of %s, declares the slot)' % ', '.join(roots)
            where = 'slot %s' % '/'.join(str(i) for i in sl)
        p('class: %s %s%s; header %s; bases %s' % (
            decl, where, why, '%s (%s)' % (h, hk) if h else 'none',
            ', '.join('%s [%s]' % (b, header_of(b)[0] or 'no header') for b in class_bases(decl)) or '-'))
        inh = [k for k in cl_all if k != decl]
        if inh:
            p('       also in the vtables of %s' % '; '.join('%s %s' % (k, slot_txt(k)) for k in inh)[:150])
    elif cl_all:
        p('class: unrelated owners %s' % '; '.join('%s %s' % (k, slot_txt(k)) for k in cl_all))
    for k, i, v in slots_:
        if not k:
            p('vtable: %08x (class unknown, start inferred) slot %d' % (v, i))
    if not slots_:
        p('class: none (no RTTI slot, no reference from a known vtable)')
    hints = name_hints(f['glob'])
    p('name hints: ' + ('; '.join(hints)[:160] if hints else 'none (no referenced string looks like a function or class name)'))

    # ---- disassembly
    p('')
    p('--- disassembly (%d instructions)' % len(ins))
    cells = []
    for i in ins:
        t = ('%s %s' % (i.mnemonic, i.op_str)).strip()
        if notes.get(i.address):
            t += ' ;' + notes[i.address][:40]
        cells.append('%06x %s' % (i.address & 0xffffff, t))
    if len(cells) <= 40:
        out.extend('  ' + c for c in cells)
    else:
        h2 = (len(cells) + 1) // 2
        for k in range(h2):
            p('  %-62s|%s' % (cells[k][:62], cells[k + h2][:62] if k + h2 < len(cells) else ''))

    # ---- fields
    p('')
    p('--- this: %s; ecx on entry: %s' % (
        ', '.join('%s on entry' % x for x in this_regs) or 'not passed in a register we track',
        'read (thiscall this)' if 'ecx' in ereads else ('this of a virtual slot, never read' if slots_ else 'not read')))
    k_for_names = cl_own[0] if cl_own else None
    mem = header_members(k_for_names) if k_for_names else {}
    if f['fields']:
        p('  %-7s %-5s %-3s %-10s %s' % ('offset', 'width', 'acc', 'type', 'member   (acc: R read, W write, A address taken)'))
        for off in sorted(f['fields']):
            x = f['fields'][off]
            acc = ''.join(c for c in 'RWA' if any(c in s for s in x['acc']))
            nm = 'vptr' if off == 0 and not x['idx'] else mem.get(off, ('unknown',))[0]
            if x['idx']:
                nm = nm[:-2] if nm.endswith('[]') else nm
                nm += '[%s]' % '/'.join(sorted(x['idx']))     # indexed: this->member[i]
            p('  +0x%-4x %-5s %-3s %-10s %s%s' % (off, '/'.join(str(w) for w in sorted(x['w'])), acc,
                                               '/'.join(sorted(x['types']))[:10], nm,
                                               '' if x['reg'] == 'ecx' else '  (via %s)' % x['reg']))
    else:
        p('  no this-relative accesses found')
    if f['vcalls']:
        vs = collections.OrderedDict()
        for obj, slot, at in f['vcalls']:
            vs.setdefault(describe(obj), []).append('%d (+0x%x) at %06x' % (slot, slot * 4, at & 0xffffff))
        for obj, lst in vs.items():
            p('  vcalls on %s: slot %s' % (obj, ', '.join(lst)))
    if free_fn:
        if f['args']:
            p('--- pointer arguments (free function; stack argument n at [esp+4+4n] on entry)')
            p('  %-6s %-7s %-5s %-3s %-10s %s' % ('arg', 'offset', 'width', 'acc', 'type', 'via'))
            for n in sorted(f['args']):
                for off in sorted(f['args'][n]):
                    x = f['args'][n][off]
                    acc = ''.join(c for c in 'RWA' if any(c in s for s in x['acc']))
                    p('  arg%-3d +0x%-4x %-5s %-3s %-10s %s%s' % (
                        n, off, '/'.join(str(w) for w in sorted(x['w'])) or '-', acc,
                        '/'.join(sorted(x['types']))[:10] or '-', x['reg'],
                        '  [%s]' % '/'.join(sorted(x['idx'])) if x['idx'] else ''))
        else:
            p('--- pointer arguments: none dereferenced (free function)')

    # ---- globals
    p('')
    groups = collections.OrderedDict()
    for g, x in f['glob'].items():
        bg, off = glob_base(g)
        groups.setdefault(bg, []).append((off, g, x))

    def gdesc(g, x):
        desc = ''
        if 'addr' in x['acc']:
            s_ = string_at(g)
            if s_:
                desc = 'string "%s"' % s_[:48]
        acc = '/'.join(sorted(x['acc']))
        ix = (' indexed by %s' % '/'.join(sorted(x['idx']))) if x.get('idx') else ''
        return '%s %s %s%s' % (('%dB' % x['w']) if x['w'] else '  ', acc,
                               desc or ('/'.join(sorted(x['types'])) or 'address taken'), ix)

    p('--- globals (%d)' % len(groups))
    for bg, mem in groups.items():
        n = data_symbol('%08x' % bg)
        nm = var_name(n, und) if n else ''
        if len(mem) == 1 and mem[0][0] == 0:
            p('  %08x %-34s %s' % (bg, nm[:34] or '(no name)', gdesc(mem[0][1], mem[0][2])))
        else:
            p('  %08x %-34s members %s' % (bg, nm[:34] or '(no name)',
                                           ', '.join('+%d' % off for off, g, x in sorted(mem))))
            for off, g, x in sorted(mem):
                p('      +%-3d %08x %s' % (off, g, gdesc(g, x)))
        if '%08x' % bg in GLOBAL_NOTES:
            p('           = %s' % GLOBAL_NOTES['%08x' % bg])

    # ---- callees
    p('')
    p('--- callees (%d)' % len(callee_list))
    for t, how in callee_list:
        s, src = symbol_of(t)
        st = status.get(t, {})
        tag = st.get('status', '?') + ((' ltcg:' + st['ltcg_suspect']) if st.get('ltcg_suspect') else '')
        ti = thunk_import(int(t, 16))
        if ti:
            p('  %s %s thunk -> %s' % (t, how, ti))
            continue
        if s:
            p('  %s %s %s  [%s; %s]' % (t, how, und.get(s, s)[:90], src.replace('matched ', ''), tag))
            continue
        cins = insns(int(t, 16), size_of(t))
        rets = sorted({c.op_str or '0' for c in cins if c.mnemonic == 'ret'})
        sites = [k for k, tt, m in f['calls'] if tt == t]
        cleanup = []
        for k in sites:
            nx = ins[k + 1] if k + 1 < len(ins) else None
            if nx is not None and nx.mnemonic == 'add' and nx.op_str.startswith('esp, '):
                cleanup.append(int(nx.op_str.split(', ')[1], 0) // 4)
        if rets and rets != ['0']:
            argtxt = 'callee pops %s byte(s): %s stack arg(s)' % ('/'.join(rets), '/'.join(str(int(x, 0) // 4) for x in rets))
        elif cleanup:
            argtxt = 'caller cleans %s arg(s) (add esp)' % '/'.join(str(c) for c in sorted(set(cleanup)))
        else:
            argtxt = 'no stack args (plain ret, no add esp)' if rets else 'no ret seen (tail jump or longer than its status size)'
        setr, use = set(), set()
        for k in sites:
            # registers written in the straight-line run before the call and not consumed by
            # a push (or otherwise read) before it: live into the call
            consumed = set()
            for j in range(k - 1, max(-1, k - 10), -1):
                pj = ins[j]
                if pj.mnemonic in ('call', 'ret') or pj.mnemonic.startswith('j'):
                    break
                for rr in regs_written(pj):
                    if rr in ('eax', 'ecx', 'edx', 'ebx', 'esi', 'edi') and rr not in consumed:
                        setr.add(rr)
                if pj.mnemonic == 'push':
                    consumed |= regs_read(pj)
            for j in range(k + 1, min(len(ins), k + 4)):
                nj = ins[j]
                rd_ = regs_read(nj)
                if 'eax' in rd_:
                    use.add('%s %s' % (nj.mnemonic, nj.op_str))
                    break
                if 'eax' in regs_written(nj) or nj.mnemonic in ('call', 'ret'):
                    break
                if nj.mnemonic.startswith('f') and 'st' in nj.op_str or nj.mnemonic in ('fstp',):
                    use.add('float in st(0): ' + nj.mnemonic)
                    break
        cr = [x for x in entry_reads(cins) if x not in ('esp', 'ebp')]
        p('  %s %s %s  [no signature; %s]' % (t, how, st.get('ghidra_name', '?'), tag))
        regargs = [x for x in cr if x in setr]
        conv = ('thiscall-like (ecx)' if regargs == ['ecx'] else
                'register args %s (LTCG custom convention)' % '/'.join(regargs) if regargs else
                'callee reads %s on entry, not set here' % '/'.join(cr) if cr else 'no register args')
        p('      args: %s' % argtxt)
        p('      regs: set here %s; callee reads on entry %s -> %s' % (
            '/'.join(sorted(setr)) or 'none', '/'.join(cr) or 'none', conv))
        p('      return: %s' % ('; '.join(sorted(use))[:90] if use else 'eax not used after the call'))
        fi = ['%s %s' % (c.mnemonic, c.op_str) for c in cins[:8]]
        p('      first: ' + ' / '.join(fi[:4]))
        if len(fi) > 4:
            p('             ' + ' / '.join(fi[4:]))

    # ---- linked types
    p('')
    linked = collections.OrderedDict()
    for k in cl_own:
        linked.setdefault(k, 'own class')
        for b in bases_of(k):
            linked.setdefault(b, 'base of %s' % k)
    for v in f['vtables']:
        linked.setdefault(vt_class.get(v, 'vtable %08x' % v), 'vtable %08x stored' % v)
    for t, _ in callee_list:
        sc = scope_of(symbol_of(t)[0])
        for k in owner_classes(t) + ([sc] if sc else []):
            linked.setdefault(k, 'class of callee %s' % t)
    p('--- linked types (%d)' % len(linked))
    shown_src = 0
    for k, why in linked.items():
        h, hk = header_of(k)
        meth = sorted((b, x) for b, x in feat.items() if k in x['classes'])
        p('  %s  (%s)  header %s' % (k, why, '%s [%s]' % (h, hk) if h else 'none'))
        if meth:
            lst = ['%s %s' % (x['name'].split('::')[-1], src_line(b)) for b, x in meth[:4]]
            p('    matched: %d: %s%s' % (len(meth), '; '.join(lst), ' ...' if len(meth) > 4 else ''))
            for b, x in sorted(meth, key=lambda m: -int(verified[m[0]]['size'])):
                if shown_src >= 2:
                    break
                body = source_body(b)
                if body:
                    shown_src += 1
                    p('    source %s %s:' % (b, x['name']))
                    out.extend('      | ' + l[:96] for l in body[:7])
                    if len(body) > 7:
                        p('      | ... (%d more lines)' % (len(body) - 7))
                    break
        else:
            p('    matched: none')

    # ---- nearest
    p('')
    p('--- nearest matched functions (callees, globals, class, address; shape minor)')
    mine = grams([shape_token(i) for i in ins])
    my_callees = {t for t, _ in callee_list}
    my_globs = {'%08x' % g for g in f['glob']}
    my_cls = set(linked)
    df_c = collections.Counter(c for x in feat.values() for c in x['callees'])
    df_g = collections.Counter(c for x in feat.values() for c in x['globs'])
    nfe = len(feat)
    w_ = lambda df: math.log((nfe + 1.0) / (df + 1.0)) / math.log(nfe + 1.0)    # normalised idf
    own_cls = set(cl_own) | {b for k in cl_own for b in bases_of(k)}
    scored = []
    for b, x in feat.items():
        if b == a:
            continue
        sc_ = set(x['callees']) & my_callees
        sg = set(x['globs']) & my_globs
        scl = (set(x['classes']) | {vt_class.get(int(v, 16), '') for v in x['vt']}) & my_cls
        dist = abs(int(b, 16) - va)
        near = max(0.0, 1 - dist / 0x4000)
        clw = 1.5 if scl & own_cls else 0.75 if scl else 0.0
        related = 2 * sum(w_(df_c[c]) for c in sc_) + 1.5 * sum(w_(df_g[g]) for g in sg) + clw + near
        shape = wjaccard(mine, collections.Counter(x['grams']))
        scored.append((related + 0.5 * shape, related, shape, b, sc_, sg, scl, dist))
    scored.sort(reverse=True)
    rel = [s for s in scored if s[1] > 0][:3]
    if not rel:
        p('  none related: no matched function shares a callee, global, class or vtable, or lies within 16 KB.')
        sh = sorted(scored, key=lambda s: -s[2])[:3]
        sh = [s for s in sh if s[2] >= 0.15]
        p('  closest by shape alone: %s' % (', '.join('%s %s (%.2f)' % (s[3], feat[s[3]]['name'][:40], s[2]) for s in sh)
                                            if sh else 'none above 0.15'))
    for tot, related, shape, b, sc_, sg, scl, dist in rel:
        x = feat[b]
        why = []
        if sc_:
            why.append('calls ' + ', '.join('%s %s' % (c, notes_name(c, und)) for c in sorted(sc_))[:70])
        if sg:
            why.append('uses ' + ', '.join(glob_name(g, und) for g in sorted(sg))[:60])
        if scl:
            why.append('class ' + ', '.join(sorted(scl)))
        if dist < 0x4000:
            why.append('%#x bytes away' % dist)
        why.append('shape %.2f' % shape)
        p('  %.2f %s %s (%s, %s bytes) %s' % (tot, b, x['name'][:50], verified[b]['status'], verified[b]['size'], src_line(b)))
        p('       why: ' + '; '.join(why))
        body = source_body(b)
        out.extend('       | ' + l[:96] for l in body[:6])
        if len(body) > 6:
            p('       | ... (%d more lines)' % (len(body) - 6))
    p('')
    p('(%d lines, %.2f s)' % (len(out) + 1, time.time() - T0))
    print('\n'.join(out))


def notes_name(c, und):
    s = symbol_of(c)[0]
    return short_name(s, und) if s and s in und else (status.get(c, {}).get('name') or '')


def glob_name(g, und):
    return glob_label(int(g, 16), und) or g


def src_line(b):
    path, line, _ = source_segment(b)
    return '%s:%s' % (path, line)


def source_body(b):
    """The function's lines: up to its closing brace at column 0 (comments of the next
    function's block are dropped)."""
    body = [l for l in source_segment(b)[2] if l.strip()]
    for k, l in enumerate(body):
        if l.rstrip() == '}' or (l.startswith(('void', 'int', 'bool')) is False and l.rstrip().endswith('}') and k == 0):
            return body[:k + 1]
    while body and body[-1].lstrip().startswith('//'):
        body.pop()
    return body


_seg_cache = {}


def source_segment(b):
    if b in _seg_cache:
        return _seg_cache[b]
    r = verified.get(b)
    res = (None, None, [])
    if r:
        try:
            lines = open(os.path.join(ROOT, r['source']), encoding='utf-8', errors='replace').read().splitlines()
        except OSError:
            lines = []
        rx = re.compile(r'^\s*//\s*@match\s+%s\b' % b, re.I)
        res = (r['source'], None, [])
        for k, l in enumerate(lines):
            if rx.match(l):
                seg = []
                for l2 in lines[k + 1:]:
                    if re.match(r'^\s*//\s*@match\b', l2):
                        break
                    seg.append(l2)
                res = (r['source'], k + 1, seg)
                break
    _seg_cache[b] = res
    return res


def string_at(v, n=160):
    """ASCII string literal (4+ printable characters) at an .rdata address, or None."""
    if not in_sec(v, '.rdata'):
        return None
    s_ = exe.read(v, n).split(b'\0')[0]
    if len(s_) >= 4 and all(32 <= c < 127 or c in (9, 10) for c in s_):
        return s_.decode('ascii')
    return None


QUAL = re.compile(r'\b[A-Za-z_]\w*(?:::[A-Za-z_~]\w*)+')
CALLISH = re.compile(r'\b([A-Za-z_]\w{2,})\s*\(')
KNOWN_SHORT = {k.split('::')[-1] for k in classes}       # RTTI class names without namespace


def name_hints(glob):
    """Function/class-like names in the string literals a function references."""
    out = []
    for g in glob:
        s_ = string_at(g)
        if not s_:
            continue
        for m in QUAL.findall(s_):
            out.append((m, g))
        for m in CALLISH.findall(s_):
            if '%' not in m:
                out.append((m + '()', g))
        t = s_.strip()
        if t in classes or t in KNOWN_SHORT:
            out.append((t + ' (class)', g))
    seen, res = set(), []
    for n, g in out:
        if n not in seen:
            seen.add(n)
            res.append('%s (%08x)' % (n, g))
    return res


def globals_report():
    """How many globals referenced by matched functions get a name, before (data rows only)
    and after the mining (data + dir32 rows confirmed by the source)."""
    feat = matched_features()
    refs = collections.Counter(g for x in feat.values() for g in x['globs'])
    var = [g for g in refs if in_sec(int(g, 16), '.data', 'CONST', '.tls')]
    lit = [g for g in refs if in_sec(int(g, 16), '.rdata')]
    old = {a for a, lst in syms.items() for s in lst if s['kind'] == 'data' and not s['symbol'].startswith('__imp_')}
    print('matched functions: %d; distinct global addresses they reference: %d '
          '(%d in .data/CONST/.tls, %d in .rdata: literals, tables, vtables)' % (len(feat), len(refs), len(var), len(lit)))
    for label, lst in (('.data variables', var), ('.rdata', lit)):
        b4 = sum(1 for g in lst if g in old)
        now = sum(1 for g in lst if g in GNAMES)
        print('  %-16s named before %3d, after mining %3d (+%d resolved), still unnamed %d'
              % (label, b4, now, now - b4, len(lst) - now))
    print('  relocation rows rejected (identifier not found in the source): %d %s'
          % (len(GREJECTED - set(GNAMES)), ' '.join(sorted(GREJECTED - set(GNAMES)))[:120]))
    newly = sorted(g for g in GNAMES if g not in old and g in refs)
    und = undname_all([GNAMES[g][0] for g in newly])
    for g in newly:
        print('    %s %-40s from %s' % (g, var_name(GNAMES[g][0], und)[:40], GNAMES[g][1]))


if __name__ == '__main__':
    if len(sys.argv) == 2 and sys.argv[1] == '--globals-report':
        globals_report()
        sys.exit(0)
    if len(sys.argv) != 2:
        print(__doc__)
        sys.exit(2)
    brief(sys.argv[1])
