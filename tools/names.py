r"""Suggest function names from strings in the original exe (analysis only).

Usage:  python tools\names.py [--examples N]

Disassembles every function in data\status.csv (capstone) and collects each immediate
operand (push imm32, mov reg/mem,imm32, lea reg,[disp32]) that points at a NUL-terminated
ASCII string in .rdata/.data. Each referenced string is classified:

  func     the whole string is a qualified name, `ns::Class::Method` (optionally `()`):
           __FUNCTION__ style, as BUFFER_FMOD's thread check logs it. Havok timer strings
           (`Tt` / `Lt` / `St` / `Et` / `Mt` / `Ft` + name) are read without the prefix.
  qualified   a longer message that contains `Class::Method` (it may name another function)
  ident    a message that starts with an identifier followed by `(`, `()` or `:`
           ("CreateTexture: failed ..."); the identifier must look like a code name
           (CamelCase, an underscore, or `::`). It may name a callee instead.
  script   a script-binding signature (`SetTCEnergy(percent : float)`, `IsFirstRun() : bool`,
           `GetText : string`, `AcceptMap()`) registered together with a handler: the name
           goes to the handler, the one code address pushed in the same call setup (between
           the previous and the next call) that starts a function in status.csv or is a
           vcall thunk (`mov eax,[ecx] / jmp [eax+N]`, a member pointer to a virtual
           method; Ghidra has no function there). The registering function gets nothing
           from these strings. Signatures registered with a null handler (script event
           declarations such as `OnEye(on : bool)`) are skipped.

Per function, candidate names are grouped; the suggestion is the name with the best kind
(func > script > qualified > ident), then the most distinct strings. Columns of
data\names.csv:

  address     function (data\status.csv) the reference is attributed to, or a vcall thunk
  region      its region in data\status.csv; `vcall_thunk` for a thunk
  status      its current status (names are never applied; status.csv is not touched)
  name        suggested name
  kind        func / script / qualified / ident (of the strings behind `name`)
  agree       distinct strings that give `name`
  conflicts   other names suggested for the same function (' | ' separated)
  confidence  high:   func, no conflict, string referenced by this function only
              medium: func with a conflict or a shared string; script; qualified with no
                      conflict
              low:    everything else (ident, conflicting qualified)
  strings     the strings behind `name` (' | ' separated, as stored in the exe)
  note        for a vcall thunk: the vtable offset it jumps through (the method is that slot
              of the registering class's vtable)

Strings reached only through pointer tables (no immediate operand in code) are not seen.
Changes nothing except data\names.csv.
"""
import argparse, bisect, collections, csv, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib
import capstone

DATA = os.path.join(tslib.ROOT, 'data')
FIELDS = ['address', 'region', 'status', 'name', 'kind', 'agree', 'conflicts', 'confidence', 'strings',
          'note']
KIND_RANK = {'func': 0, 'script': 1, 'qualified': 2, 'ident': 3}

ID = r'~?[A-Za-z_]\w*'
QUAL = r'[A-Za-z_]\w*(?:::' + ID + r')+'
RE_FUNC = re.compile(r'^(' + QUAL + r')(?:\(\))?$')
RE_QUAL = re.compile(r'(?<![\w:])(' + QUAL + r')')
RE_HAVOK_TIMER = re.compile(r'^[TLSEMF]t(?=[A-Za-z_]\w*:\S*$)')
RE_IDENT = re.compile(r'^(' + ID + r'(?:::' + ID + r')*)\s*(\(\)|\(|:)')
SCRIPT_TYPES = r'(?:string|bool|float|int|object|void|vector|entity|\*)'
# Name(args) [: type], where args is empty or declares types / defaults; or Name : type
RE_SCRIPT = re.compile(r'^(\w+)(?:\s*\((?:[^()]*[:=][^()]*)?\)(?:\s*:\s*' + SCRIPT_TYPES + r')?'
                       r'|\s*:\s*' + SCRIPT_TYPES + r')\s*$')
RE_HEX = re.compile(r'0x[0-9a-f]+')
RE_BRACKET = re.compile(r'\[[^\]]*\]')
PRINTABLE = set(range(0x20, 0x7f)) | {9, 10, 13}


def code_like(name):
    """An identifier that reads as a code name, not an English word."""
    last = name.split('::')[-1].lstrip('~')
    if '::' in name:
        return True
    if '_' in last.strip('_') and re.search(r'[A-Za-z]', last):
        return True
    return bool(re.search(r'[a-z][A-Z]', last) or re.search(r'^[A-Z]{2,}[a-z]', last))


def classify(s):
    """(kind, name) for a string that names code, else None. script is decided later."""
    t = RE_HAVOK_TIMER.sub('', s)
    m = RE_FUNC.match(t)
    if m:
        return 'func', m.group(1)
    if RE_SCRIPT.match(s):
        return 'script', RE_SCRIPT.match(s).group(1)
    m = RE_QUAL.search(t)
    if m and m.group(1).split('::')[-1].startswith('m_'):
        m = None                             # a data member, not a method
    if m and not re.search(r'[\\/]', t[max(0, m.start() - 1):m.start()]):
        return 'qualified', m.group(1)
    m = RE_IDENT.match(t)
    if m:
        rest = t[m.end():]
        if m.group(2) == ':' and rest[:1] in ('\\', '/'):
            return None                      # a path or URL
        if code_like(m.group(1)):
            return 'ident', m.group(1)
    return None


class Strings:
    def __init__(self, exe):
        self.e = exe
        self.data = [(va, va + size, roff, rsize) for name, va, size, roff, rsize in exe.sections
                     if name in ('.rdata', '.data')]
        self.cache = {}

    def at(self, va):
        if va in self.cache:
            return self.cache[va]
        s = None
        for lo, hi, roff, rsize in self.data:
            if lo <= va < lo + rsize:
                off = roff + va - lo
                end = self.e.data.find(b'\0', off, off + 512)
                raw = self.e.data[off:end] if end > off else b''
                if len(raw) >= 4 and all(c in PRINTABLE for c in raw):
                    s = raw.decode('ascii')
                break
        self.cache[va] = s
        return s


def operand_values(mn, op):
    """Immediate values an instruction loads as a pointer (not memory it reads)."""
    if mn == 'lea':
        m = re.search(r'\[(0x[0-9a-f]+)\]', op)
        return [int(m.group(1), 16)] if m else []
    if mn not in ('push', 'mov'):
        return []
    return [int(h, 16) for h in RE_HEX.findall(RE_BRACKET.sub('', op))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--examples', type=int, default=20)
    args = ap.parse_args()

    exe = tslib.original_exe()
    strings = Strings(exe)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    with open(os.path.join(DATA, 'status.csv'), newline='') as f:
        rows = list(csv.DictReader(f))
    info = {int(r['address'], 16): r for r in rows}
    starts = set(info)
    thunks = VcallThunks(exe, md)

    # (function, kind, name, string, string address)
    cands = []
    refs_of = collections.defaultdict(set)   # string address -> functions referencing it
    script_unbound = 0
    for r in rows:
        fa, size = int(r['address'], 16), int(r['size'])
        ins = list(md.disasm_lite(exe.read(fa, size), fa))
        for i, (ad, ln, mn, op) in enumerate(ins):
            for v in operand_values(mn, op):
                s = strings.at(v)
                if s is None:
                    continue
                c = classify(s)
                if c is None:
                    continue
                kind, name = c
                if kind == 'script':
                    handler = script_handler(ins, i, starts, thunks)
                    if handler is None:
                        script_unbound += 1
                    else:
                        cands.append((handler, 'script', name, s, v))
                    continue
                refs_of[v].add(fa)
                cands.append((fa, kind, name, s, v))

    per_func = collections.defaultdict(list)
    for c in cands:
        per_func[c[0]].append(c)

    out = []
    for fa, cs in per_func.items():
        groups = collections.defaultdict(lambda: {'kinds': set(), 'strings': {}})
        for _, kind, name, s, v in cs:
            g = groups[name]
            g['kinds'].add(kind)
            g['strings'][v] = s
        def key(item):
            name, g = item
            return (min(KIND_RANK[k] for k in g['kinds']), -len(g['strings']), name)
        ranked = sorted(groups.items(), key=key)
        name, g = ranked[0]
        kind = min(g['kinds'], key=KIND_RANK.get)
        conflicts = [n for n, _ in ranked[1:]]
        shared = any(len(refs_of[v]) > 1 for v in g['strings'] if v in refs_of)
        if kind == 'func' and not conflicts and not shared:
            conf = 'high'
        elif kind in ('func', 'script') or (kind == 'qualified' and not conflicts):
            conf = 'medium'
        else:
            conf = 'low'
        if fa in info:
            region, status, note = info[fa]['region'], info[fa]['status'], ''
        else:
            region, status = 'vcall_thunk', ''
            note = 'virtual slot +0x%x (slot %d) of the registering class' % (thunks.slot[fa], thunks.slot[fa] // 4)
        out.append({'address': '%08x' % fa, 'region': region, 'status': status,
                    'name': name, 'kind': kind, 'agree': len(g['strings']),
                    'conflicts': ' | '.join(conflicts), 'confidence': conf, 'note': note,
                    'strings': ' | '.join(g['strings'][v] for v in sorted(g['strings']))})
    out.sort(key=lambda d: d['address'])
    with open(os.path.join(DATA, 'names.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=FIELDS)
        w.writeheader()
        w.writerows(out)

    print('referenced name strings: %d (script signatures without a handler skipped: %d)'
          % (len({c[4] for c in cands}), script_unbound))
    print('functions with a suggested name: %d' % len(out))
    by = collections.Counter((d['region'], d['confidence']) for d in out)
    for region in sorted({d['region'] for d in out}):
        print('  %-10s %5d  (high %d, medium %d, low %d)' % (
            region, sum(v for (rg, _), v in by.items() if rg == region),
            by[(region, 'high')], by[(region, 'medium')], by[(region, 'low')]))
    kinds = collections.Counter(d['kind'] for d in out)
    print('  by kind: ' + ', '.join('%s %d' % kv for kv in sorted(kinds.items())))
    if args.examples:
        # spread over kinds (saber functions and thunks), evenly through each kind's list
        print('\nexamples:')
        pools = collections.defaultdict(list)
        for d in out:
            if d['region'] in ('saber', 'vcall_thunk'):
                pools[(d['kind'], d['region'] == 'vcall_thunk')].append(d)
        keys = sorted(pools, key=lambda k: (KIND_RANK[k[0]], k[1]))
        quota = {k: 0 for k in keys}
        left = args.examples
        while left and any(quota[k] < len(pools[k]) for k in keys):
            for k in keys:
                if left and quota[k] < len(pools[k]):
                    quota[k] += 1
                    left -= 1
        picked = []
        for k in keys:
            pool, q = pools[k], quota[k]
            picked += [pool[j * len(pool) // q] for j in range(q)]
        for d in sorted(picked, key=lambda d: d['address']):
            print('  %s %-11s %-6s %-9s %-34s %s' % (d['address'], d['region'], d['confidence'], d['kind'],
                                                    d['name'], d['strings'][:60].replace('\n', ' ')))
    print('\nwrote data\\names.csv')


class VcallThunks:
    """Compiler vcall thunks `mov eax,[ecx] / jmp [eax+N]` (member pointers to virtual
    methods); Ghidra makes no function for them. slot: thunk address -> N."""
    RE_JMP = re.compile(r'^dword ptr \[eax(?: \+ (0x[0-9a-f]+|\d+))?\]$')

    def __init__(self, exe, md):
        self.e, self.md, self.slot = exe, md, {}
        self.text = [(va, va + size) for name, va, size, _, _ in exe.sections if name == '.text']

    def __contains__(self, va):
        if va in self.slot:
            return True
        if not any(lo <= va < hi for lo, hi in self.text):
            return False
        ins = list(self.md.disasm_lite(self.e.read(va, 12), va))
        if len(ins) >= 2 and ins[0][2:] == ('mov', 'eax, dword ptr [ecx]') and ins[1][2] == 'jmp':
            m = self.RE_JMP.match(ins[1][3])
            if m:
                self.slot[va] = int(m.group(1) or '0', 0)
                return True
        return False


def script_handler(ins, i, starts, thunks):
    """The function start or vcall thunk pushed in the same call setup as instruction i,
    if exactly one."""
    lo = i
    while lo > 0 and ins[lo - 1][2] != 'call':
        lo -= 1
    hi = i
    while hi < len(ins) and ins[hi][2] != 'call':
        hi += 1
    found = set()
    for ad, ln, mn, op in ins[lo:hi]:
        if mn in ('push', 'mov'):
            for v in operand_values(mn, op):
                if v in starts or v in thunks:
                    found.add(v)
    return found.pop() if len(found) == 1 else None


if __name__ == '__main__':
    main()
