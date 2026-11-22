r"""Guardrails shared by the verify tools (verify.py, ltcgcheck.py, reverify.py).

Not a command. Provides:
  scan_source()     reject inline assembly and other forbidden constructs unless tagged
  record()          write data\verified.csv (the only writer; status.py reads it)
  obj_symbol_pairs() symbols an .obj function refers to, with their original addresses
  bump_attempt()    count attempts per function and enforce the attempt cap
  context_diff()    first differing instruction with context, for --brief output

Forbidden in source (code only; comments and string literals are ignored):
  __asm, _asm, _emit, __emit, naked     allowed only on a line tagged  // ASM_ALLOWED: reason
  noinline                              allowed only on a line tagged  // HINT: reason
A function whose segment (from its @match line to the next @match line) holds a tagged
line, or any function in a file with a tagged line before its first @match line or in a
local #include, is recorded as matched_hint, never as plain matched.
"""
import csv, datetime, hashlib, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib

VERIFIED = os.path.join(tslib.ROOT, 'data', 'verified.csv')
ATTEMPTS = os.path.join(tslib.ROOT, 'data', 'attempts.csv')
VFIELDS = ['address', 'status', 'kind', 'source', 'symbol', 'size', 'source_sha256',
           'bytes_sha256', 'flags', 'hint', 'date']
AFIELDS = ['address', 'attempts', 'last_result']
ATTEMPT_CAP = 6

ASM_WORDS = re.compile(r'\b(__asm|_asm|__emit|_emit|naked)\b')
HINT_WORDS = re.compile(r'\b(noinline)\b')
ASM_TAG = re.compile(r'//\s*ASM_ALLOWED:\s*(\S.*)$')
HINT_TAG = re.compile(r'//\s*HINT:\s*(\S.*)$')
MATCH_LINE = re.compile(r'@match\s+([0-9a-fA-F]+)\s+(\d+)\s+(\S+)(?:[ \t]+([^\s]+))?')
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"')


# ---------------------------------------------------------------- source scan

def _code_lines(text):
    """Source lines with comments and string/char literals blanked (line count kept)."""
    out, i, n = [], 0, len(text)
    buf = []
    state = None
    while i < n:
        c = text[i]
        nxt = text[i + 1] if i + 1 < n else ''
        if state is None:
            if c == '/' and nxt == '/':
                state = 'line'; i += 2; continue
            if c == '/' and nxt == '*':
                state = 'block'; i += 2; continue
            if c in '"\'':
                state = c; buf.append(' '); i += 1; continue
            buf.append(c)
        elif state == 'line':
            if c == '\n':
                state = None; buf.append(c)
        elif state == 'block':
            if c == '*' and nxt == '/':
                state = None; i += 2; continue
            if c == '\n':
                buf.append(c)
        else:                                   # inside a literal
            if c == '\\':
                i += 2; continue
            if c == state:
                state = None
            elif c == '\n':
                state = None; buf.append(c)
        i += 1
    return ''.join(buf).split('\n')


def marks(path):
    """[(line number, address, size, name_part, friendly)] for every @match line."""
    out = []
    with open(path, errors='replace') as f:
        for ln, line in enumerate(f, 1):
            m = MATCH_LINE.search(line)
            if m:
                out.append((ln, m.group(1).lower().zfill(8), int(m.group(2)), m.group(3), m.group(4) or ''))
    return out


def _scan_file(path, seen):
    """Return (violations, tags) for one file and its local includes.
    tags: [(line, kind, reason, file)] for tagged forbidden lines."""
    path = os.path.abspath(path)
    if path in seen:
        return [], []
    seen.add(path)
    with open(path, errors='replace') as f:
        raw = f.read()
    raw_lines = raw.split('\n')
    code = _code_lines(raw)
    viol, tags = [], []
    for k, line in enumerate(code):
        rl = raw_lines[k] if k < len(raw_lines) else ''
        for words, tag, kind in ((ASM_WORDS, ASM_TAG, 'asm'), (HINT_WORDS, HINT_TAG, 'hint')):
            m = words.search(line)
            if not m:
                continue
            t = tag.search(rl)
            if t:
                tags.append((k + 1, kind, t.group(1).strip(), path))
            else:
                viol.append((path, k + 1, m.group(1), rl.strip()))
        inc = INCLUDE.match(rl)
        if inc:
            cands = [os.path.join(os.path.dirname(path), inc.group(1))]
            cfg = tslib.load_config()
            cands += [os.path.join(d, inc.group(1)) for d in cfg['paths'].get('include_dirs', '').split(';') if d.strip()]
            for c in cands:
                if os.path.exists(c):
                    v2, t2 = _scan_file(c, seen)
                    viol += v2
                    # a tag inside an include applies to the whole including file
                    tags += [(0, kd, r, f) for _, kd, r, f in t2]
                    break
    return viol, tags


def scan_source(path, quiet=False):
    """Check a source file. Returns (ok, hints) where hints maps each @match index to a
    list of 'ASM_ALLOWED: reason' / 'HINT: reason' strings. Prints violations."""
    viol, tags = _scan_file(path, set())
    if viol and not quiet:
        print('REJECTED: %s contains forbidden constructs without a tag:' % path)
        for f, ln, word, text in viol:
            print('  %s:%d  [%s]  %s' % (os.path.relpath(f, tslib.ROOT), ln, word, text[:100]))
        print('Inline assembly is not a match. If it is genuinely in the original source, tag the')
        print('line with  // ASM_ALLOWED: reason  (asm)  or  // HINT: reason  (noinline); the function')
        print('is then recorded as matched_hint, never as matched.')
    ms = marks(path)
    hints = {i: [] for i in range(len(ms))}
    me = os.path.abspath(path)
    for ln, kind, reason, f in tags:
        label = ('ASM_ALLOWED: ' if kind == 'asm' else 'HINT: ') + reason
        if f != me or ln == 0 or not ms or ln < ms[0][0]:
            targets = range(len(ms))                 # file-wide
        else:
            targets = [max(i for i, m in enumerate(ms) if m[0] <= ln)]
        for i in targets:
            if label not in hints[i]:
                hints[i].append(label)
    return not viol, hints


# ---------------------------------------------------------------- hashes / records

def sha256_file(path):
    """SHA-256 of a source file with CRLF normalised to LF (git checkouts on Windows
    rewrite line endings; that must not count as a source change)."""
    with open(path, 'rb') as f:
        return hashlib.sha256(f.read().replace(b'\r\n', b'\n')).hexdigest()


def sha256_masked(data, mask):
    b = bytes(0 if mask[k] else data[k] for k in range(len(data)))
    return hashlib.sha256(b).hexdigest()


def relsrc(path):
    return os.path.relpath(os.path.abspath(path), tslib.ROOT).replace('\\', '/')


def load_verified():
    if not os.path.exists(VERIFIED):
        return {}
    with open(VERIFIED, newline='') as f:
        return {r['address']: r for r in csv.DictReader(f)}


def record(address, status, kind, source, symbol, size, bytes_sha, flags, hint):
    """Write (or replace) the verification record for one address."""
    assert status in ('matched', 'matched_hint')
    recs = load_verified()
    recs[address] = dict(address=address, status=status, kind=kind, source=relsrc(source),
                         symbol=symbol, size=str(size), source_sha256=sha256_file(source),
                         bytes_sha256=bytes_sha, flags=flags, hint=' | '.join(hint),
                         date=datetime.date.today().isoformat())
    with open(VERIFIED, 'w', newline='') as f:
        w = csv.DictWriter(f, VFIELDS)
        w.writeheader()
        for a in sorted(recs):
            w.writerow(recs[a])


def obj_symbol_pairs(obj_path, part, va, size, exe):
    """[(symbol, original address, kind)] for one compiled .obj function: its own symbol
    (kind self) and every named DIR32/REL32 relocation inside the compared bytes."""
    obj = tslib.Obj(open(obj_path, 'rb').read())
    found, _ = obj.find_function(part)
    if found is None:
        return []
    sec, start, end = found
    n = end - start
    if size and 0 < size < n:
        n = size
    pairs = [] if tslib.anonymous_symbol(obj.found_name) else [(obj.found_name, va, 'self')]
    return pairs + tslib.obj_symbol_pairs(obj, start, n, sec, va, exe)


def apply_result(rows, address, status, name):
    """Set status in the loaded status.csv rows (caller saves)."""
    for r in rows:
        if r['address'] == address:
            r['status'] = status
            if name:
                r['name'] = name
            return True
    return False


# ---------------------------------------------------------------- attempts

def _load_attempts():
    if not os.path.exists(ATTEMPTS):
        return {}
    with open(ATTEMPTS, newline='') as f:
        return {r['address']: r for r in csv.DictReader(f)}


def bump_attempt(rows, address, result):
    """Count one failed attempt (once per run per address). At the cap, mark the function
    near with a note. Returns the new count."""
    cur = next((r for r in rows if r['address'] == address), None)
    if cur is not None and cur['status'] in ('matched', 'matched_hint', 'ltcg', 'library', 'middleware', 'patched'):
        return 0
    att = _load_attempts()
    a = att.get(address, dict(address=address, attempts='0', last_result=''))
    a['attempts'] = str(int(a['attempts']) + 1)
    a['last_result'] = result[:160]
    att[address] = a
    with open(ATTEMPTS, 'w', newline='') as f:
        w = csv.DictWriter(f, AFIELDS)
        w.writeheader()
        for k in sorted(att):
            w.writerow(att[k])
    n = int(a['attempts'])
    if n >= ATTEMPT_CAP and cur is not None and cur['status'] != 'near':
        cur['status'] = 'near'
        note = 'attempt cap (%d) reached: %s' % (ATTEMPT_CAP, result[:120])
        cur['notes'] = (cur['notes'] + '; ' + note) if cur.get('notes') else note
    return n


def attempts_of(address):
    a = _load_attempts().get(address)
    return int(a['attempts']) if a else 0


# ---------------------------------------------------------------- brief diff

def decoder():
    try:
        import capstone
    except ImportError:
        return None
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    return md


def fmt_insn(i):
    return '%-22s %s %s' % (i.bytes.hex(' '), i.mnemonic, i.op_str)


def context_diff(a, b, k, ctx=3, a_base=None, b_base=None):
    """Lines showing instruction k (the first difference) with ctx instructions around it."""
    lines = []
    lo, hi = max(0, k - ctx), k + ctx + 1
    for j in range(lo, hi):
        if j >= len(a) and j >= len(b):
            break
        mark = '>>' if j == k else '  '
        ia = fmt_insn(a[j]) if j < len(a) else '(end)'
        ib = fmt_insn(b[j]) if j < len(b) else '(end)'
        oa = '+%04x' % (a[j].address - a_base) if j < len(a) and a_base is not None else '     '
        lines.append('    %s %s %-48s | %s' % (mark, oa, ia[:48], ib))
    return lines


def obj_first_diff(data, mask, orig, va):
    """For an .obj function: decode ours (at the original address) and the original, return
    (index, ours_insns, orig_insns) of the first instruction that differs, or None."""
    md = decoder()
    if md is None:
        return None
    ours = list(md.disasm(bytes(data), va))
    theirs = list(md.disasm(bytes(orig), va))
    for k in range(max(len(ours), len(theirs))):
        if k >= len(ours) or k >= len(theirs):
            return k, ours, theirs
        io, it = ours[k], theirs[k]
        if io.size != it.size:
            return k, ours, theirs
        off = io.address - va
        for j in range(io.size):
            if not mask[off + j] and io.bytes[j] != it.bytes[j]:
                return k, ours, theirs
    return None
