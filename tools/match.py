r"""Guardrails shared by the verify tools (verify.py, ltcgcheck.py, reverify.py).

Not a command. Provides:
  scan_source()     reject inline assembly and other forbidden constructs unless tagged
  record()          write data\verified.csv (the only writer; status.py reads it)
  obj_symbol_pairs() symbols an .obj function refers to, with their original addresses
  bump_attempt()    count attempts per function and enforce the attempt cap
  context_diff()    first differing instruction with context, for --brief output

Forbidden in source (code only; comments and string literals are ignored, except that
string literals are read for the byte-string check):
  __asm, _asm, _emit, __emit, naked     allowed only on a line tagged  // ASM_ALLOWED: reason
  __declspec(allocate(...)), #pragma section, #pragma code_seg (also as __pragma(...))
                                        allowed only on a line tagged  // ASM_ALLOWED: reason
  long byte-array initialisers: a brace initialiser of 16 or more integer/char literals for
  a char-typed (1-byte) declaration, or a run of adjacent string literals holding 16 or
  more hex/octal escapes                allowed only when the line where the initialiser or
                                        string starts is tagged  // ASM_ALLOWED: reason
  noinline                              allowed only on a line tagged  // HINT: reason
  // @flags FLAGS                       at most one such line, before the first @match line,
                                        in the source file itself (not in an #include); FLAGS
                                        holds one or more of ALLOWED_FLAGS and nothing else
A function whose segment (from its @match line to the next @match line) holds a tagged
line, or any function in a file with a tagged line before its first @match line or in an
#include (local "..." or <...> found in include_dirs), gets a tagged status: matched_asm
when any of its tags is ASM_ALLOWED, else matched_hint; never plain matched.

Per-file flags (file_flags): a valid  // @flags FLAGS  line replaces every ALLOWED_FLAGS
member of config.ini [compiler] flags for that file; the other config flags (/c /EHsc /MT)
stay. So  // @flags /O2 /Ob2 /Oy /GS /Gy  builds without /arch:SSE and /fp:fast.

Raw-offset constructs (raw_counts), counted per function and written to the raw column of
data\verified.csv (yes/no); they change no status:
  char pad...[      arrays named pad
  (char *)X + N     char-pointer casts with an offset added or subtracted
  *(T *)(...)       dereference of a cast to a parenthesised expression
Counted only inside the function's own segment (its @match line up to the next @match line);
code before the first @match line and included headers are not counted.

@match lines: a line is an @match line only when, after leading whitespace, it starts with
// followed by @match (marks()). A @match token anywhere else (in code, inside another comment,
after other text) is ignored.

Attempts (bump_attempt): data\attempts.csv keeps, per address, the SHA-256 of the function's own
source segment (segment_hashes(); CRLF normalised) at its last counted attempt. A failed check
counts only when that hash differs, so re-running on unchanged source never counts. A row
without a hash (made before segment hashes) stores the hash on its first run and counts
nothing; counting starts only when the hash changes. A new address counts its first run.

Tail rule (tail_rule): the original bytes after address+SIZE up to the next 16-byte boundary
are int3/nop padding, and the last instruction of the original range is a terminator (ret,
ret imm16, jmp, int3) or a call followed by padding; checked even when the range ends exactly
on a 16-byte boundary.

Jump tables (jump_table): a range may end with a switch jump table after its last instruction
(ret, ret imm16 or jmp): an npad filler of 0-3 bytes, then a 4-aligned run of 4-byte absolute addresses,
each pointing at an instruction start inside the function, the run referenced by a
`jmp dword ptr [reg*4 + table]` in the code. SIZE counts the table; the padding check applies
after it. Our table must point at the same offsets (table_entries_check; matchcheck.check for
objects, ltcgcheck.compare for the LTCG link); a table that fails any condition is refused.
"""
import csv, datetime, hashlib, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tslib

VERIFIED = os.path.join(tslib.ROOT, 'data', 'verified.csv')
ATTEMPTS = os.path.join(tslib.ROOT, 'data', 'attempts.csv')
VFIELDS = ['address', 'status', 'kind', 'source', 'symbol', 'size', 'source_sha256',
           'bytes_sha256', 'flags', 'cl', 'hint', 'date', 'raw']
MATCHED = ('matched', 'matched_hint', 'matched_asm')
AFIELDS = ['address', 'attempts', 'last_result', 'src_hash']
ATTEMPT_CAP = 6

ASM_WORDS = re.compile(r'\b(__asm|_asm|__emit|_emit|naked)\b')
HINT_WORDS = re.compile(r'\b(noinline)\b')
ASM_TAG = re.compile(r'//\s*ASM_ALLOWED:\s*(\S.*)$')
HINT_TAG = re.compile(r'//\s*HINT:\s*(\S.*)$')
MATCH_LINE = re.compile(r'^\s*//\s*@match\s+([0-9a-fA-F]+)\s+(\d+)\s+(\S+)(?:[ \t]+([^\s]+))?')
SEG_WORDS = re.compile(r'(__declspec\s*\([^)]*\ballocate\b|#\s*pragma\s+(?:section|code_seg)\b'
                       r'|__pragma\s*\(\s*(?:section|code_seg)\b)')
INCLUDE = re.compile(r'^\s*#\s*include\s*([<"])([^">]+)[">]')
BYTE_ARRAY_MIN = 16
LITERALS = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'')
ESCAPE = re.compile(r'\\(?:x[0-9a-fA-F]+|[0-7]{1,3})')
INT_OR_CHAR = re.compile(r"^[-+]?\s*(?:0[xX][0-9a-fA-F]+|\d+)[uUlLiI0-9]*$|^'[^']*'$")
FLAGS_LINE = re.compile(r'^\s*//\s*@flags\b(.*)$')
ALLOWED_FLAGS = ('/arch:SSE', '/arch:SSE2', '/fp:precise', '/fp:fast', '/fp:strict',
                 '/O1', '/O2', '/Ox', '/Os', '/Ot', '/Ob0', '/Ob1', '/Ob2', '/Oi', '/Oi-',
                 '/Oy', '/Oy-', '/GS', '/GS-', '/Gy', '/Gy-', '/GF', '/GF-')
RAW_PATTERNS = (
    ('char pad[', re.compile(r'\bchar\s+pad\w*\s*\[')),
    ('(char *) + offset', re.compile(
        r'\(\s*(?:const\s+)?(?:unsigned\s+|signed\s+)?char\s*(?:const\s*)?\*\s*\)\s*'
        r'(?:\w+(?:\s*(?:->|\.)\s*\w+)*|\([^()]*\))\s*\)?\s*(?:\+(?![+=])|-(?![-=>]))\s*\w')),
    ('*(T *)(...)', re.compile(
        r'\*\s*\(\s*(?:(?:const|volatile|unsigned|signed|struct|class)\s+)*[A-Za-z_][\w:<>, ]*?'
        r'\s*\*+\s*(?:const\s*)?\)\s*\(')),
)
BYTE_TYPE = re.compile(r'\b(?:char|BYTE|UCHAR|CHAR|INT8|UINT8|uint8_t|int8_t|__int8)\b')


# ---------------------------------------------------------------- source scan

def _code_lines(text, keep_literals=False):
    """Source lines with comments and string/char literals blanked (line count kept).
    With keep_literals, only comments are blanked."""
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
                state = c; buf.append(c if keep_literals else ' '); i += 1; continue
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
                if keep_literals:
                    buf.append(text[i:i + 2])
                i += 2; continue
            if c == state:
                state = None
                if keep_literals:
                    buf.append(c)
            elif c == '\n':
                state = None; buf.append(c)
            elif keep_literals:
                buf.append(c)
        i += 1
    return ''.join(buf).split('\n')


def _byte_arrays(raw):
    """[(line, description)] for long byte-array initialisers and long escaped byte strings."""
    text = '\n'.join(_code_lines(raw, keep_literals=True))
    out = []
    # runs of adjacent string literals with many numeric escapes; literal contents are then
    # hidden so that braces inside literals do not count
    flat = list(text)
    run_start, run_end, run_n = None, None, 0
    for m in LITERALS.finditer(text):
        for k in range(m.start() + 1, m.end() - 1):
            if flat[k] != '\n':
                flat[k] = 'x'
        if m.group(0)[0] != '"':
            continue
        n = len(ESCAPE.findall(m.group(0)))
        if run_start is not None and not text[run_end:m.start()].strip():
            run_n += n
        else:
            if run_start is not None and run_n >= BYTE_ARRAY_MIN:
                out.append((text.count('\n', 0, run_start) + 1, 'byte string (%d escapes)' % run_n))
            run_start, run_n = m.start(), n
        run_end = m.end()
    if run_start is not None and run_n >= BYTE_ARRAY_MIN:
        out.append((text.count('\n', 0, run_start) + 1, 'byte string (%d escapes)' % run_n))
    flat = ''.join(flat)
    # brace initialisers (nested braces flattened) of a char-typed declaration
    pairs, stack = [], []
    for i, c in enumerate(flat):
        if c == '{':
            stack.append(i)
        elif c == '}' and stack:
            pairs.append((stack.pop(), i))
    pairs.sort()
    covered = -1
    for st, en in pairs:
        if st < covered:
            continue
        toks = [t.strip() for t in re.split(r'[,{}]', flat[st + 1:en])]
        toks = [t for t in toks if t]
        if len(toks) < BYTE_ARRAY_MIN or not all(INT_OR_CHAR.match(t) for t in toks):
            continue
        k = st
        while k > 0 and flat[k - 1] not in ';{}':
            k -= 1
        if not BYTE_TYPE.search(flat[k:st]):
            continue
        out.append((flat.count('\n', 0, st) + 1, 'byte array (%d literals)' % len(toks)))
        covered = en
    return out


def _source_lines(path):
    """Lines of a source file, CRLF normalised, split on LF only (so line numbers agree
    between marks(), segment_hashes() and raw_counts())."""
    with open(path, 'rb') as f:
        data = f.read().replace(b'\r\n', b'\n')
    return data.decode('latin-1').split('\n')


def marks(path):
    """[(line number, address, size, name_part, friendly)] for every @match line: a line that,
    after leading whitespace, starts with // followed by @match. A @match token anywhere
    else is ignored."""
    out = []
    for ln, line in enumerate(_source_lines(path), 1):
        m = MATCH_LINE.match(line)
        if m:
            out.append((ln, m.group(1).lower().zfill(8), int(m.group(2)), m.group(3), m.group(4) or ''))
    return out


NO_SEGMENT = hashlib.sha256(b'').hexdigest()      # segment hash when no source segment is known


def segment_hashes(path):
    """{address: SHA-256} of each function's own source segment: from its @match line up to
    (not including) the next @match line, or to the end of the file; CRLF normalised. An
    address with several @match lines in the file hashes its segments joined in file order."""
    lines = _source_lines(path)
    ms = marks(path)
    segs = {}
    for k, m in enumerate(ms):
        lo = m[0] - 1
        hi = ms[k + 1][0] - 1 if k + 1 < len(ms) else len(lines)
        segs.setdefault(m[1], []).append('\n'.join(lines[lo:hi]))
    return {a: hashlib.sha256('\n\x00\n'.join(t).encode('latin-1')).hexdigest()
            for a, t in segs.items()}


def segment_hash_for(address, paths):
    """Segment hash of `address` over several source files (one file's hash, or a hash of the
    per-file hashes in the order of `paths`); NO_SEGMENT when no file has an @match line
    for it."""
    parts = []
    for p in paths:
        if os.path.isfile(p):
            h = segment_hashes(p).get(address)
            if h:
                parts.append(h)
    if not parts:
        return NO_SEGMENT
    return parts[0] if len(parts) == 1 else hashlib.sha256(' '.join(parts).encode()).hexdigest()


def _resolve_include(path, inc):
    """Path of the file an #include match names, or None when it is not found locally:
    "..." looks next to the file first, then in include_dirs; <...> only in include_dirs."""
    name = inc.group(2)
    cands = [os.path.join(os.path.dirname(path), name)] if inc.group(1) == '"' else []
    cfg = tslib.load_config()
    cands += [os.path.join(d.strip(), name) for d in cfg['paths'].get('include_dirs', '').split(';') if d.strip()]
    for c in cands:
        if os.path.exists(c):
            return c
    return None


def flag_lines(path):
    """[(line number, [tokens])] for every  // @flags  line of one file."""
    out = []
    with open(path, errors='replace') as f:
        for ln, line in enumerate(f, 1):
            m = FLAGS_LINE.match(line)
            if m:
                out.append((ln, m.group(1).split()))
    return out


def _flag_violations(path, top):
    """[(path, line, word, text)] for misplaced or invalid  // @flags  lines."""
    fl = flag_lines(path)
    if not top:
        return [(path, ln, '@flags in an #include', '// @flags ' + ' '.join(t)) for ln, t in fl]
    ms = marks(path)
    viol = []
    for k, (ln, toks) in enumerate(fl):
        txt = '// @flags ' + ' '.join(toks)
        if k > 0:
            viol.append((path, ln, 'second @flags line', txt))
        if ms and ln > ms[0][0]:
            viol.append((path, ln, '@flags after the first @match', txt))
        if not toks:
            viol.append((path, ln, '@flags without flags', txt))
        for t in toks:
            if t not in ALLOWED_FLAGS:
                viol.append((path, ln, 'flag not allowed: ' + t, txt))
    return viol


def flag_errors(path):
    """Texts of the @flags violations of a source file (empty when its flags are valid)."""
    return ['%s:%d %s' % (os.path.relpath(f, tslib.ROOT), ln, w)
            for f, ln, w, _ in _flag_violations(os.path.abspath(path), True)]


def file_flags(path, default):
    """The cl flags for one source file: `default` (config.ini [compiler] flags) when it has
    no @flags line, else the default flags that are not in ALLOWED_FLAGS followed by the
    declared ones. Assumes a valid @flags line (see flag_errors)."""
    fl = flag_lines(path)
    if not fl:
        return default
    keep = [t for t in default.split() if t not in ALLOWED_FLAGS]
    return ' '.join(keep + fl[0][1])


def _raw_hits(path):
    """[(line, kind)] raw-offset constructs in one file (code only; includes are not read)."""
    text = '\n'.join(_code_lines('\n'.join(_source_lines(path))))
    hits = []
    for kind, pat in RAW_PATTERNS:
        for m in pat.finditer(text):
            hits.append((text.count('\n', 0, m.start()) + 1, kind))
    return hits


def raw_counts(path):
    """{@match index: number of raw-offset constructs} for a source file, counted only inside
    each function's own segment (its @match line up to the next @match line); code before
    the first @match line and included headers are not counted."""
    ms = marks(path)
    counts = {i: 0 for i in range(len(ms))}
    for ln, _kind in _raw_hits(path):
        if not ms or ln < ms[0][0]:
            continue
        counts[max(i for i, m in enumerate(ms) if m[0] <= ln)] += 1
    return counts


def _scan_file(path, seen, top=True):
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
    viol, tags = _flag_violations(path, top), []
    for k, line in enumerate(code):
        rl = raw_lines[k] if k < len(raw_lines) else ''
        for words, tag, kind in ((ASM_WORDS, ASM_TAG, 'asm'), (SEG_WORDS, ASM_TAG, 'asm'),
                                 (HINT_WORDS, HINT_TAG, 'hint')):
            m = words.search(line)
            if not m:
                continue
            t = tag.search(rl)
            if t:
                tags.append((k + 1, kind, t.group(1).strip(), path))
            else:
                viol.append((path, k + 1, m.group(1), rl.strip()))
        inc = INCLUDE.match(rl)
        if inc and line.strip():                # not inside a comment
            c = _resolve_include(path, inc)
            if c:
                v2, t2 = _scan_file(c, seen, top=False)
                viol += v2
                # a tag inside an include applies to the whole including file
                tags += [(0, kd, r, f) for _, kd, r, f in t2]
    for ln, what in _byte_arrays(raw):
        rl = raw_lines[ln - 1] if ln - 1 < len(raw_lines) else ''
        t = ASM_TAG.search(rl)
        if t:
            tags.append((ln, 'asm', t.group(1).strip(), path))
        else:
            viol.append((path, ln, what, rl.strip()))
    return viol, tags


def scan_source(path, quiet=False):
    """Check a source file. Returns (ok, hints) where hints maps each @match index to a
    list of 'ASM_ALLOWED: reason' / 'HINT: reason' strings. Prints violations."""
    viol, tags = _scan_file(path, set())
    if viol and not quiet:
        print('REJECTED: %s contains forbidden constructs without a tag:' % path)
        for f, ln, word, text in viol:
            print('  %s:%d  [%s]  %s' % (os.path.relpath(f, tslib.ROOT), ln, word, text[:100]))
        print('Inline assembly, code placed by section and raw code bytes are not a match. If one is')
        print('genuinely in the original source, tag the line with  // ASM_ALLOWED: reason  (or, for')
        print('noinline,  // HINT: reason ); the function is then recorded as matched_asm (or')
        print('matched_hint), never as matched. A // @flags line may appear once, before the first')
        print('@match line, with only these flags: ' + ' '.join(ALLOWED_FLAGS))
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


def match_status(hints):
    """Status for an exact match with these tags: matched_asm when any tag is ASM_ALLOWED,
    matched_hint when there are only HINT tags, matched when untagged."""
    if any(h.startswith('ASM_ALLOWED:') for h in hints):
        return 'matched_asm'
    return 'matched_hint' if hints else 'matched'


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


CL_BANNER = re.compile(r'Version\s+(\d+\.\d+\.\d+\.\d+)')


def cl_version(banner_path):
    """cl version from the banner file a build writes next to its output (build.bat:
    NAME.clver beside NAME.obj; ltcgbuild.bat: ltcg.clver), or None if missing/unreadable."""
    try:
        with open(banner_path, errors='replace') as f:
            m = CL_BANNER.search(f.read())
    except OSError:
        return None
    return m.group(1) if m else None


def flags_used(flags_path):
    """The exact cl flags a build wrote next to its output (build.bat: NAME.flags beside
    NAME.obj; ltcgbuild.bat: NAME.flags per object in build_dir\\ltcg), or None if missing."""
    try:
        with open(flags_path, errors='replace') as f:
            t = ' '.join(f.read().split())
    except OSError:
        return None
    return t or None


def record(address, status, kind, source, symbol, size, bytes_sha, flags, hint, cl, raw):
    """Write (or replace) the verification record for one address. raw: the number of
    raw-offset constructs in the function (written as yes/no)."""
    assert status in MATCHED
    assert cl, 'the cl version is required'
    recs = load_verified()
    recs[address] = dict(address=address, status=status, kind=kind, source=relsrc(source),
                         symbol=symbol, size=str(size), source_sha256=sha256_file(source),
                         bytes_sha256=bytes_sha, flags=flags, cl=cl, hint=' | '.join(hint),
                         date=datetime.date.today().isoformat(), raw='yes' if raw else 'no')
    with open(VERIFIED, 'w', newline='') as f:
        w = csv.DictWriter(f, VFIELDS, restval='')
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
    data, mask = tslib.masked(sec, start, end)
    n = tslib.trimmed_len(data, mask)       # the whole function; never cut to size
    pairs = [] if tslib.anonymous_symbol(obj.found_name) else [(obj.found_name, va, 'self')]
    return pairs + tslib.obj_symbol_pairs(obj, start, n, sec, va, exe)


MAX_PAD = 15


def size_rule(address, size, rows, exe):
    r"""Size rule 1. None when the @match SIZE is acceptable for this address, else a
    'SIZE MISMATCH: ...' text. SIZE must equal the size in data\status.csv, or be smaller
    when the original bytes from address+SIZE to address+status size are all int3/nop
    padding (at most MAX_PAD bytes). (Rule 2, our compiled function being exactly SIZE
    bytes without trailing padding, is checked by matchcheck.check / ltcgcheck.compare.)
    The tail rule (tail_rule) is checked first, independent of data\status.csv."""
    tail = tail_rule(address, size, exe)
    if tail:
        return tail
    r = next((x for x in rows if x['address'] == address), None)
    if r is None:
        return 'SIZE MISMATCH: %s is not in data\\status.csv' % address
    ss = int(r['size'])
    if size == ss:
        return None
    if size < ss and ss - size <= MAX_PAD:
        gap = exe.read(int(address, 16) + size, ss - size)
        if len(gap) == ss - size and all(b in tslib.PAD_BYTES for b in gap):
            return None
        return ('SIZE MISMATCH: @match size %d, data\\status.csv size %d, and the original bytes '
                'between them are not all int3/nop padding' % (size, ss))
    return 'SIZE MISMATCH: @match size %d, data\\status.csv size %d' % (size, ss)


TERMINATORS = ('ret', 'jmp', 'int3')          # capstone mnemonics; ret covers ret imm16
# cl's npad fillers that align a switch jump table to 4 bytes after the function's last instruction
NPAD = (b'', b'\x90', b'\x8b\xff', b'\x8d\x49\x00')
TABLE_TERMINATORS = ('ret', 'jmp')   # the code before a jump table ends with ret / ret imm16 / jmp


def _whole(md, exe, va, size):
    """Instructions of the original range va..va+size, or None unless they end exactly there."""
    code = exe.read(va, size)
    insns = list(md.disasm(code, va)) if size > 0 and len(code) == size else []
    if not insns or insns[-1].address + insns[-1].size != va + size:
        return None
    return insns


def _table_refs(insns, lo, hi):
    """Displacements of `jmp dword ptr [reg*4 + disp]` instructions with lo <= disp < hi."""
    out = []
    for i in insns:
        if i.mnemonic != 'jmp' or i.size < 7 or len(i.operands) != 1 or i.operands[0].type != 3:
            continue                                  # 3 = X86_OP_MEM
        m = i.operands[0].mem
        if m.base == 0 and m.index != 0 and m.scale == 4 and lo <= (m.disp & 0xffffffff) < hi:
            out.append(m.disp & 0xffffffff)
    return out


def jump_table(address, size, exe):
    r"""Switch jump table after the last instruction of the original range address..address+SIZE.
    Returns (None, None) when no `jmp dword ptr [reg*4 + T]` in the range refers into it (no
    table), (info, None) for a valid table, or (None, reason) when the table is refused.
    Valid means all of:
      - T (the lowest referenced table address) is 4-aligned, and T..address+SIZE is a whole
        run of 4-byte entries (at least one);
      - the bytes between the last instruction and T are one cl npad filler (NPAD, 0-3 bytes);
      - address..code_end decodes to whole instructions and the last one is ret, ret imm16
        or jmp (not int3: cl fills before a table with npad, never int3);
      - every entry is an absolute address inside address..code_end at an instruction start.
    info = dict(code_end, table, entries (absolute), filler (bytes))."""
    va = int(address, 16) if isinstance(address, str) else address
    end = va + size
    md = decoder()
    if md is None:
        return None, 'the jump-table check needs capstone (pip install capstone)'
    code = exe.read(va, size)
    if len(code) != size:
        return None, None
    # Decode from the start; decoding stops being meaningful at the table, but every jmp that
    # uses it comes before it.
    refs = [d for d in _table_refs(md.disasm(code, va), va, end)]
    if not refs:
        return None, None
    t = min(refs)
    if t % 4 or (end - t) % 4 or end - t < 4:
        return None, ('the jump table at %08x is not a 4-aligned run of 4-byte entries ending at %08x'
                      % (t, end))
    for k in range(4):
        filler = exe.read(t - k, k)
        if filler not in NPAD:
            continue
        insns = _whole(md, exe, va, t - k - va)
        if insns is None or insns[-1].mnemonic not in TABLE_TERMINATORS:
            continue
        if any(i.address >= t - k for i in insns):
            continue
        if min(_table_refs(insns, va, end) or [None]) != t:
            continue                                  # the reference must be in the code part
        starts = {i.address for i in insns}
        code_end = t - k
        entries = list(struct.unpack('<%dI' % ((end - t) // 4), exe.read(t, end - t)))
        bad = [e for e in entries if not (va <= e < code_end and e in starts)]
        if bad:
            return None, ('jump-table entr%s %s at %08x %s not point at an instruction start inside '
                          '%s..%08x' % ('y' if len(bad) == 1 else 'ies', ', '.join('%08x' % e for e in bad[:4]),
                                        t, 'does' if len(bad) == 1 else 'do', '%08x' % va, code_end))
        return dict(code_end=code_end, table=t, entries=entries, filler=filler), None
    return None, ('the code before the jump table at %08x does not end with ret/jmp followed '
                  'by an npad filler of 0-3 bytes' % t)


def table_entries_check(info, va, our_entries, our_filler):
    r"""Compare our jump table with the original one (info from jump_table, original function at
    va). our_entries: our entries as offsets from our function's start (None where unresolved);
    our_filler: our bytes between the last instruction and the table. Returns None or a reason."""
    if our_filler != info['filler']:
        return 'npad filler before the jump table differs (%s vs %s)' % (
            our_filler.hex(' ') or 'none', info['filler'].hex(' ') or 'none')
    want = [e - va for e in info['entries']]
    if len(our_entries) != len(want):
        return 'jump table has %d entries, original %d' % (len(our_entries), len(want))
    for k, (o, w) in enumerate(zip(our_entries, want)):
        if o != w:
            return 'jump-table entry %d points at +%s, original +%x' % (
                k, 'unresolved' if o is None else '%x' % o, w)
    return None


def tail_rule(address, size, exe):
    r"""Tail rule, independent of data\status.csv. None when
      1. the original bytes from address+SIZE up to the next 16-byte boundary are all
         int3/nop padding (none to check when address+SIZE is on a boundary), and
      2. the original range address..address+SIZE decodes to whole instructions and its last
         instruction is a terminator (ret, ret imm16, jmp, int3), or a call followed by
         padding (the byte at address+SIZE is int3/nop); this holds even when address+SIZE
         is on a 16-byte boundary; or
      2b. the range ends with a switch jump table that jump_table() accepts (the code before
         it ends with a terminator; SIZE counts the table, and 1. applies after it);
    else a 'SIZE MISMATCH: ...' text."""
    va = int(address, 16)
    end = va + size
    n = -end % 16
    if n:
        tail = exe.read(end, n)
        if len(tail) != n or not all(b in tslib.PAD_BYTES for b in tail):
            return ('SIZE MISMATCH: the original bytes from %08x (%s+%d) to the next 16-byte boundary '
                    'are not all int3/nop padding: %s' % (end, address, size, tail.hex(' ') or 'unreadable'))
    md = decoder()
    if md is None:
        return 'SIZE MISMATCH: the tail rule needs capstone (pip install capstone)'
    insns = _whole(md, exe, va, size)
    if insns is not None and insns[-1].mnemonic in TERMINATORS and not _table_refs(insns, va, end):
        return None
    info, why = jump_table(va, size, exe)
    if info:
        return None
    if why:
        return 'SIZE MISMATCH: %s+%d: %s' % (address, size, why)
    if insns is None:
        return ('SIZE MISMATCH: the original range %s+%d does not decode to whole instructions '
                'ending at %08x' % (address, size, end))
    last = insns[-1]
    if last.mnemonic in TERMINATORS:
        return None
    if last.mnemonic == 'call':
        nxt = exe.read(end, 1)
        if len(nxt) == 1 and nxt[0] in tslib.PAD_BYTES:
            return None
        return ('SIZE MISMATCH: the original range %s+%d ends with a call (%s) not followed by '
                'int3/nop padding' % (address, size, last.op_str))
    return ('SIZE MISMATCH: the last instruction of the original range %s+%d is not a terminator '
            '(ret/jmp/int3, or a call followed by padding): %08x %s %s'
            % (address, size, last.address, last.mnemonic, last.op_str))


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


def _save_attempts(att):
    with open(ATTEMPTS, 'w', newline='') as f:
        w = csv.DictWriter(f, AFIELDS, restval='')
        w.writeheader()
        for k in sorted(att):
            w.writerow(att[k])


def bump_attempt(rows, address, result, src_hash):
    """Count one failed attempt (once per run per address), but only when src_hash (the
    SHA-256 of the function's own source segment, see segment_hashes) differs from the hash
    stored at the last counted attempt for this address: re-running on unchanged source
    never counts. At the cap, mark the function near with a note.
    Returns (count, counted): the attempt count after this call and whether it counted."""
    cur = next((r for r in rows if r['address'] == address), None)
    if cur is not None and cur['status'] in MATCHED + ('ltcg', 'library', 'middleware', 'patched'):
        return 0, False
    att = _load_attempts()
    a = att.get(address)
    if a is not None and not a.get('src_hash'):
        # a row without a hash (made before segment hashes): store the hash and count
        # nothing; counting starts only when the segment changes from this one
        a['src_hash'] = src_hash
        _save_attempts(att)
        return int(a['attempts']), False
    if a is None:
        a = dict(address=address, attempts='0', last_result='', src_hash='')
    if a['src_hash'] == src_hash:
        return int(a['attempts']), False
    a['attempts'] = str(int(a['attempts']) + 1)
    a['last_result'] = result[:160]
    a['src_hash'] = src_hash
    att[address] = a
    _save_attempts(att)
    n = int(a['attempts'])
    if n >= ATTEMPT_CAP and cur is not None and cur['status'] != 'near':
        cur['status'] = 'near'
        note = 'attempt cap (%d) reached: %s' % (ATTEMPT_CAP, result[:120])
        cur['notes'] = (cur['notes'] + '; ' + note) if cur.get('notes') else note
    return n, True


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
