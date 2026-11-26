r"""Source generator for trivial functions (stage 1: two templates).

  A  scalar deleting destructors of the exact thiscall shape
       plain module:  push esi / mov esi,ecx / call DTOR / test byte ptr [esp+8],1 / je /
                      push esi / call 007e45e0 / add esp,4 / mov eax,esi / pop esi / ret 4
       LTCG module:   push esi / mov esi,ecx / call DTOR / test byte ptr [esp+8],1 / mov eax,esi /
                      je / call 007f5290 / mov eax,esi / pop esi / ret 4
  B  empty functions (ret / ret N) and return-constant functions

Usage (from the repo root):
  python gen\gen.py select BATCH NA NB    choose NA template-A and NB template-B functions,
                                          write the plan to scratch\BATCH_plan.json
  python gen\gen.py emit BATCH            write headers and candidate sources (no @match lines)
  (then build:  tools\build.bat src\BATCH.cpp   and   tools\ltcgbuild.bat)
  python gen\gen.py precheck BATCH        compare the builds read-only (matchcheck.check /
                                          ltcgcheck.compare), log every variant in data\genlog.csv
  python gen\gen.py finalize BATCH        rewrite the sources with @match lines for the matched
                                          functions only, drop the rest, write data\genclasses.csv
  (then record:  python tools\verify.py src\BATCH.cpp --record
                 python tools\ltcgcheck.py src\ltcg\BATCH_gl.cpp --record)

Generation is deterministic from the disassembly. This script never runs the tools and never
writes data\status.csv, data\symbols.csv, data\verified.csv or data\attempts.csv; it reads
data\symbols.csv only to avoid names that would conflict.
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
TYPES_GEN = os.path.join(ROOT, 'src', 'types', 'gen')
NOGL_LIST = os.path.join(ROOT, 'src', 'ltcg', 'nogl.txt')
PLAIN_FREE, LTCG_FREE = 0x7e45e0, 0x7f5290
MAX_VARIANTS = 4

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def plan_path(batch):
    return os.path.join(ROOT, 'scratch', batch + '_plan.json')


# ---------------------------------------------------------------------------------------
# Inputs

class World:
    def __init__(self):
        self.exe = tslib.original_exe()
        self.status = list(csv.DictReader(open(os.path.join(DATA, 'status.csv'), newline='')))
        self.by_addr = {int(r['address'], 16): r for r in self.status}
        self.rtti_slot = set()
        for fn in ('classes.csv', 'classes_middleware.csv'):
            for r in csv.DictReader(open(os.path.join(DATA, fn), newline='')):
                for a in r['method_addrs'].split():
                    self.rtti_slot.add(int(a, 16))
        self.named = {}                      # address -> symbol name (data\symbols.csv, read only)
        for r in csv.DictReader(open(os.path.join(DATA, 'symbols.csv'), newline='')):
            self.named.setdefault(int(r['address'], 16), r['symbol'])
        rd = [s for s in self.exe.sections if s[0] == '.rdata'][0]
        self.rlo, self.rhi = rd[1], rd[1] + rd[2]
        self.rdata = self.exe.read(self.rlo, rd[2])
        self.refs = collections.defaultdict(list)
        for off in range(0, len(self.rdata) - 3, 4):
            v = struct.unpack_from('<I', self.rdata, off)[0]
            if self.is_code(v):
                self.refs[v].append(self.rlo + off)
        self.vt_starts = self._vtable_starts()

    def is_code(self, v):
        return 0x401000 <= v < 0x9cb000

    def is_rdata(self, v):
        return self.rlo <= v < self.rhi

    def dword(self, va):
        return struct.unpack_from('<I', self.rdata, va - self.rlo)[0]

    def _vtable_starts(self):
        """.rdata addresses that code stores as an object's vtable pointer:
        mov dword ptr [reg], imm32 (C7 00-07 minus 04/05) or [reg+d8] (C7 40-47 d8)."""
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
        """(vtable start, slot) when fva is referenced from exactly one .rdata slot whose
        vtable start (walking back over code pointers) is a code-stored vtable start."""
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


def text_of(ins):
    return [(i.mnemonic + ' ' + i.op_str).strip() for i in ins]


# ---------------------------------------------------------------------------------------
# Template detection

SDD_PLAIN = ['push esi', 'mov esi, ecx', 'call D', 'test byte ptr [esp + 8], 1', 'je J',
             'push esi', 'call 0x7e45e0', 'add esp, 4', 'mov eax, esi', 'pop esi', 'ret 4']
SDD_LTCG = ['push esi', 'mov esi, ecx', 'call D', 'test byte ptr [esp + 8], 1', 'mov eax, esi',
            'je J', 'call 0x7f5290', 'mov eax, esi', 'pop esi', 'ret 4']


def match_sdd(t):
    for kind, pat in (('plain', SDD_PLAIN), ('ltcg', SDD_LTCG)):
        if len(t) != len(pat):
            continue
        dtor = None
        ok = True
        for x, p in zip(t, pat):
            if p == 'call D':
                m = re.match(r'call 0x([0-9a-f]+)$', x)
                if not m:
                    ok = False
                    break
                dtor = int(m.group(1), 16)
            elif p == 'je J':
                ok = x.startswith('je ')
            elif x != p:
                ok = False
            if not ok:
                break
        if ok:
            return kind, dtor
    return None, None


RET = re.compile(r'^ret(?: (0x[0-9a-f]+|\d+))?$')


def ret_bytes(last):
    m = RET.match(last)
    if not m:
        return None
    return int(m.group(1), 0) if m.group(1) else 0


def match_const(t, w):
    """(ret type, return expression or None, stack bytes) for an empty / return-constant body."""
    if not t:
        return None
    n = ret_bytes(t[-1])
    if n is None or n % 4:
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
        v = int(m.group(1), 0)
        return ('bool', 'true', n) if v == 1 else None
    m = re.match(r'mov eax, (0x[0-9a-f]+|\d+)$', b)
    if m:
        v = int(m.group(1), 0)
        if 0x400000 <= v < 0x1200000:        # looks like an address: needs a symbol, not stage 1
            return None
        if v >= 0x80000000:
            v -= 1 << 32
        return ('int', str(v), n)
    if b == 'fldz':
        return ('float', '0.0f', n)
    if b == 'fld1':
        return ('float', '1.0f', n)
    return None


# ---------------------------------------------------------------------------------------
# select

def eligible(w):
    """Every template-A / template-B candidate, with the reason for each exclusion counted."""
    skipped = collections.Counter()
    # destructor sharing is decided over every SDD of either shape in the Saber region
    dtor_users = collections.Counter()
    shapes = {}
    for r in w.status:
        if r['region'] != 'saber' or int(r['size']) > 64:
            continue
        a = int(r['address'], 16)
        t = text_of(w.insns(a, int(r['size'])))
        kind, dtor = match_sdd(t)
        if kind:
            dtor_users[dtor] += 1
        shapes[a] = (t, kind, dtor)
    cands = []
    for r in w.status:
        if r['region'] != 'saber' or r['status'] != 'unstarted' or int(r['size']) >= 100:
            continue
        a = int(r['address'], 16)
        if a not in shapes:
            continue
        t, kind, dtor = shapes[a]
        const = None if kind else match_const(t, w)
        if not kind and not const:
            continue
        tpl = 'A' if kind else 'B'
        if a in w.rtti_slot:
            skipped[(tpl, 'slot of an RTTI class')] += 1
            continue
        vt, why = w.vtable_of(a)
        if vt is None:
            skipped[(tpl, why)] += 1
            continue
        if w.has_locator(vt[0]):
            skipped[(tpl, 'vtable of an RTTI class')] += 1
            continue
        if w.named.get(a):
            skipped[(tpl, 'already named in symbols.csv')] += 1
            continue
        c = dict(address='%08x' % a, size=int(r['size']), template=tpl, vtable='%08x' % vt[0], slot=vt[1])
        if tpl == 'A':
            if dtor_users[dtor] != 1:
                skipped[(tpl, 'destructor shared by %s deleting destructors' % ('several' if dtor_users[dtor] > 1 else '0'))] += 1
                continue
            if dtor in w.rtti_slot or w.named.get(dtor):
                skipped[(tpl, 'destructor already named')] += 1
                continue
            c.update(module=kind, dtor='%08x' % dtor)
        else:
            rt, expr, n = const
            c.update(module='plain', rettype=rt, expr=expr, nargs=n // 4,
                     shape=' ; '.join(t))
        cands.append(c)
    return cands, skipped


def cmd_select(batch, na, nb):
    w = World()
    cands, skipped = eligible(w)
    done = set()
    if os.path.exists(GENLOG):
        done = {r['address'] for r in csv.DictReader(open(GENLOG, newline=''))}
    cands = [c for c in cands if c['address'] not in done]
    A = [c for c in cands if c['template'] == 'A']
    B = [c for c in cands if c['template'] == 'B']
    # A: half plain, half LTCG, lowest addresses first
    plain = [c for c in A if c['module'] == 'plain']
    ltcg = [c for c in A if c['module'] == 'ltcg']
    pick_a = plain[:na // 2] + ltcg[:na - min(na // 2, len(plain))]
    pick_a = pick_a[:na]
    # B: round-robin over the body shapes (sorted), lowest address first within a shape
    by_shape = collections.OrderedDict()
    for c in sorted(B, key=lambda c: (c['shape'], c['address'])):
        by_shape.setdefault(c['shape'], []).append(c)
    pick_b = []
    while len(pick_b) < nb and any(by_shape.values()):
        for s in list(by_shape):
            if by_shape[s] and len(pick_b) < nb:
                pick_b.append(by_shape[s].pop(0))
    plan = dict(batch=batch, functions=pick_a + pick_b)
    os.makedirs(os.path.dirname(plan_path(batch)), exist_ok=True)
    json.dump(plan, open(plan_path(batch), 'w'), indent=1)
    print('eligible: A %d (plain %d, ltcg %d), B %d' % (len(A), len(plain), len(ltcg), len(B)))
    print('excluded:')
    for (tpl, why), n in sorted(skipped.items()):
        print('  %s  %-55s %d' % (tpl, why, n))
    print('picked %d A + %d B -> %s' % (len(pick_a), len(pick_b), plan_path(batch)))
    for c in plan['functions']:
        print('  %s %s %-5s %3d vt %s slot %d %s' % (c['template'], c['address'], c['module'], c['size'],
              c['vtable'], c['slot'], c.get('dtor') or c.get('shape')))


# ---------------------------------------------------------------------------------------
# emit

def cls(vt):
    return 'Gen_' + vt


def params(n):
    return ', '.join('int a%d' % i for i in range(n))


def variants(c):
    """Up to MAX_VARIANTS source variants, deterministic. Each variant is (decl, definition)."""
    k = cls(c['vtable'])
    if c['template'] == 'A':
        # the class's own virtual destructor, out of line; the deleting destructor is emitted
        # by the compiler with the vtable
        return [('virtual ~%s();' % k, None)]
    name = 'vf%02x' % c['slot']
    rt, expr, n = c['rettype'], c['expr'], c['nargs']
    body = '{\n}' if expr is None else '{\n    return %s;\n}' % expr
    return [('virtual %s %s(%s);' % (rt, name, params(n)),
             '%s %s::%s(%s)\n%s' % (rt, k, name, params(n), body))]


def mangled_part(c):
    k = cls(c['vtable'])
    if c['template'] == 'A':
        return '??_G%s@@' % k
    return '?vf%02x@%s@@' % (c['slot'], k)


def friendly(c):
    k = cls(c['vtable'])
    if c['template'] == 'A':
        return "%s::`scalar deleting destructor'" % k
    return '%s::vf%02x' % (k, c['slot'])


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', newline='\r\n') as f:
        f.write(text)


def header_text(vt, members, batch):
    k = cls(vt)
    g = 'TYPES_GEN_%s_H' % vt.upper()
    lines = ['// Generated by gen\\gen.py (%s). Placeholder for the class whose vtable is at %s' % (batch, vt),
             '// (no RTTI locator: real name unknown, listed in data/genclasses.csv). Only the slots',
             '// generated so far are declared, not in vtable order; members unknown.',
             '#ifndef %s' % g, '#define %s' % g, '', 'struct %s {' % k]
    for decl, comment in members:
        lines.append('    %-40s // %s' % (decl, comment))
    lines += ['};', '', '#endif', '']
    return '\n'.join(lines)


def emit(batch, funcs, final):
    """Write headers and sources for funcs. final=False: candidate markers; True: @match lines."""
    by_cls = collections.OrderedDict()
    for c in sorted(funcs, key=lambda c: (c['vtable'], c['template'], c['slot'])):
        by_cls.setdefault(c['vtable'], []).append(c)
    os.makedirs(TYPES_GEN, exist_ok=True)
    for vt, cs in by_cls.items():
        mem = []
        for c in cs:
            decl, _ = variants(c)[c.get('variant', 0)]
            if c['template'] == 'A':
                mem.append((decl, '%s; scalar deleting destructor %s (slot %d)' % (c['dtor'], c['address'], c['slot'])))
            else:
                mem.append((decl, '%s (slot %d)' % (c['address'], c['slot'])))
        write(os.path.join(TYPES_GEN, cls(vt) + '.h'), header_text(vt, mem, batch))

    def mark(c):
        tag = '// @match' if final else '// gen-candidate'
        return '%s %s %d %s %s' % (tag, c['address'], c['size'], mangled_part(c), friendly(c))

    plain = [c for c in funcs if c['module'] == 'plain']
    ltcg = [c for c in funcs if c['module'] == 'ltcg']
    inc = lambda prefix, cs: ['#include "%stypes/gen/%s.h"' % (prefix, cls(v))
                              for v in sorted({c['vtable'] for c in cs})]
    # --- plain source
    L = ['// Generated by gen\\gen.py (%s): scalar deleting destructors of plain modules (free' % batch,
         '// through operator delete 007e45e0) and empty / return-constant functions. Built plain;',
         '// not linked into the LTCG build: its factories call operator new, and a caller outside',
         "// /GL makes LTCG drop the stand-in's eax convention (src/ltcg/batch14_gl.cpp clone slots)."]
    L += inc('', plain) + ['']
    sdd_plain = [c for c in plain if c['template'] == 'A']
    for c in plain:
        L.append(mark(c))
        if c['template'] == 'A':
            L.append('// (emitted by the compiler with the vtable; the factory below builds it)')
        else:
            L.append(variants(c)[c.get('variant', 0)][1])
        L.append('')
    if sdd_plain:
        L.append('// ---------------------------------------------------------------------------')
        L.append('// Factories: they build the vtables, so that the deleting destructors are emitted.')
        L.append('')
        for c in sdd_plain:
            k = cls(c['vtable'])
            L.append('%s *GenNew_%s() { return new %s; }' % (k, c['vtable'], k))
        L.append('')
    write(os.path.join(ROOT, 'src', batch + '.cpp'), '\n'.join(L))
    # --- LTCG source
    L = ['// Generated by gen\\gen.py (%s): scalar deleting destructors of LTCG modules (operator' % batch,
         '// delete inlined, free through 007f5290 with the pointer in eax: src/ltcg/batch5b.cpp).',
         '// The destructors are stubs in src/ltcg/nogl/%s_stubs.cpp.' % batch]
    L += inc('../', ltcg) + ['']
    for c in ltcg:
        L.append(mark(c))
    L.append('')
    if ltcg:
        L.append('// ---------------------------------------------------------------------------')
        L.append('// Harness: factories reached through volatile pointers; deleting through the vtable.')
        L.append('')
        for c in ltcg:
            k = cls(c['vtable'])
            L.append('static %s *GenNew_%s() { return new %s; }' % (k, c['vtable'], k))
            L.append('%s *(*volatile g_%sNew_%s)() = GenNew_%s;' % (k, batch, c['vtable'], c['vtable']))
        L.append('')
        L.append('void LTCG_ROOTS_%s_gl()' % batch)
        L.append('{')
        for c in ltcg:
            L.append('    delete g_%sNew_%s();' % (batch, c['vtable']))
        L.append('}')
        L.append('')
    write(os.path.join(ROOT, 'src', 'ltcg', batch + '_gl.cpp'), '\n'.join(L))
    # --- nogl stubs: the destructors of the LTCG classes only (src/BATCH.cpp is not linked there)
    stub = [c for c in ltcg if c['template'] == 'A']
    L = ['// Link stubs for src/ltcg/%s_gl.cpp (generated by gen\\gen.py), compiled' % batch,
         '// WITHOUT /GL (src/ltcg/nogl.txt): the destructors the deleting destructors call. Not',
         '// part of any comparison.']
    L += inc('../../', stub) + ['']
    L.append('volatile int g_%sSink;' % batch)
    L.append('')
    for i, c in enumerate(stub):
        k = cls(c['vtable'])
        L.append('%s::~%s() { g_%sSink = %d; }   // %s' % (k, k, batch, i + 1, c['dtor']))
    L.append('')
    write(os.path.join(ROOT, 'src', 'ltcg', 'nogl', batch + '_stubs.cpp'), '\n'.join(L))
    # --- nogl.txt: list the stubs once; never the plain source (see its header comment)
    lines = open(NOGL_LIST, newline='').read().replace('\r\n', '\n').split('\n')
    lines = [l for l in lines if l != '..\\%s.cpp' % batch]
    for want in ('nogl\\%s_stubs.cpp' % batch,):
        if want not in lines:
            while lines and lines[-1] == '':
                lines.pop()
            lines += [want, '']
    with open(NOGL_LIST, 'w', newline='\r\n') as f:
        f.write('\n'.join(lines))


def cmd_emit(batch):
    plan = json.load(open(plan_path(batch)))
    emit(batch, plan['functions'], final=False)
    print('emitted %d candidates for %s' % (len(plan['functions']), batch))


# ---------------------------------------------------------------------------------------
# precheck (read-only compare) and the generator log

def log_rows(rows):
    new = not os.path.exists(GENLOG)
    with open(GENLOG, 'a', newline='') as f:
        wr = csv.writer(f, lineterminator='\r\n')
        if new:
            wr.writerow(['address', 'template', 'variant', 'result'])
        for r in rows:
            wr.writerow(r)


def cmd_precheck(batch):
    import matchcheck, ltcgcheck
    cfg = tslib.load_config()
    plan = json.load(open(plan_path(batch)))
    bdir = cfg['paths']['build_dir']
    obj = os.path.join(bdir, batch + '.obj')
    orig = ltcgcheck.Image(cfg['paths']['exe'], original=True)
    ours = ltcgcheck.Image(os.path.join(bdir, 'ltcg', 'ltcg.exe'))
    syms = ltcgcheck.read_map(os.path.join(bdir, 'ltcg', 'ltcg.map'))
    exe = tslib.original_exe()
    logs = []
    for c in plan['functions']:
        va = int(c['address'], 16)
        v = c.get('variant', 0)
        if c['module'] == 'plain':
            st, nd = matchcheck.check(obj, mangled_part(c), va, c['size'], exe, quiet=True)
            res = {'match': 'match', 'near': 'differ: %s bytes' % nd, 'differ': 'differ: %s bytes' % nd,
                   'size': 'size differs', 'error': 'not in object'}[st]
        else:
            r = ltcgcheck.compare(orig, ours, syms, mangled_part(c), va, c['size'])
            res = 'match' if r['ok'] else (r['error'] or 'differ: instruction %d (%s)' % r['first'])
        c['result'] = res
        logs.append([c['address'], c['template'], 'v%d' % (v + 1), res])
        print('%s %s %-5s v%d  %s' % (c['template'], c['address'], c['module'], v + 1, res))
    log_rows(logs)
    json.dump(plan, open(plan_path(batch), 'w'), indent=1)
    n = sum(1 for c in plan['functions'] if c['result'] == 'match')
    print('%d of %d match' % (n, len(plan['functions'])))


# ---------------------------------------------------------------------------------------
# finalize

def cmd_finalize(batch):
    plan = json.load(open(plan_path(batch)))
    ok = [c for c in plan['functions'] if c.get('result') == 'match']
    gone = {c['vtable'] for c in plan['functions']} - {c['vtable'] for c in ok}
    for vt in gone:
        p = os.path.join(TYPES_GEN, cls(vt) + '.h')
        if os.path.exists(p):
            os.remove(p)
    emit(batch, ok, final=True)
    rows = []
    if os.path.exists(GENCLASSES):
        rows = list(csv.DictReader(open(GENCLASSES, newline='')))
    have = {r['placeholder'] for r in rows}
    for vt in sorted({c['vtable'] for c in ok}):
        if cls(vt) not in have:
            rows.append(dict(placeholder=cls(vt), vtable=vt, batch=batch))
    with open(GENCLASSES, 'w', newline='') as f:
        wr = csv.DictWriter(f, ['placeholder', 'vtable', 'batch'], lineterminator='\r\n')
        wr.writeheader()
        wr.writerows(rows)
    print('finalized %s: %d functions with @match lines, %d classes (%d headers dropped)'
          % (batch, len(ok), len({c['vtable'] for c in ok}), len(gone)))


if __name__ == '__main__':
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        sys.exit(2)
    if a[0] == 'select':
        cmd_select(a[1], int(a[2]), int(a[3]))
    elif a[0] == 'emit':
        cmd_emit(a[1])
    elif a[0] == 'precheck':
        cmd_precheck(a[1])
    elif a[0] == 'finalize':
        cmd_finalize(a[1])
    else:
        print(__doc__)
        sys.exit(2)
