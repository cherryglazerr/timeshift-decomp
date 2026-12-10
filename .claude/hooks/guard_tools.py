r"""PreToolUse hook: block changes to the verification tools, build scripts, config and records.

Protected: tools/verify.py, matchcheck.py, ltcgcheck.py, tslib.py, match.py, reverify.py,
symcheck.py, status.py, cfg.py, build.bat, ltcgbuild.bat, vcenv.bat; data/verified.csv,
symbols.csv, attempts.csv; config.ini; .claude/settings.json, settings.local.json and this hook.

Permission deny rules in .claude/settings.json cover the built-in file tools and the shell
commands Claude Code recognises (redirections, sed, tee). This hook adds a check for
Bash/PowerShell commands that name a protected file together with anything that can write,
move or delete it (python open() for writing, Set-Content, cp/mv/rm, git checkout, ...), and
repeats the file-tool check for Edit/Write/NotebookEdit. open() counts only when its mode
contains w, a, x or + (or is not a plain string literal); `truncate` counts only as a command
word; `git stash list` and `git stash show` are reads.

Running a protected tool (python tools\verify.py ...) and reading one are allowed.
Exit 2 with a message on stderr blocks the call. To change the tools, the user removes
this hook and the deny rules from .claude/settings.json.
"""
import json, re, sys

PROTECTED = [
    r'tools/verify\.py', r'tools/matchcheck\.py', r'tools/ltcgcheck\.py', r'tools/tslib\.py',
    r'tools/match\.py', r'tools/reverify\.py', r'tools/symcheck\.py', r'tools/status\.py',
    r'tools/cfg\.py', r'tools/build\.bat', r'tools/ltcgbuild\.bat', r'tools/vcenv\.bat',
    r'data/verified\.csv', r'data/symbols\.csv', r'data/attempts\.csv', r'config\.ini',
    r'\.claude/settings\.json', r'\.claude/settings\.local\.json', r'\.claude/hooks/guard_tools\.py',
]
# basenames too, for commands run from inside tools/, data/ or .claude/
BASENAMES = [r'verify\.py', r'matchcheck\.py', r'ltcgcheck\.py', r'tslib\.py', r'match\.py',
             r'reverify\.py', r'symcheck\.py', r'status\.py', r'cfg\.py', r'build\.bat',
             r'ltcgbuild\.bat', r'vcenv\.bat', r'verified\.csv', r'symbols\.csv', r'attempts\.csv',
             r'settings\.json', r'settings\.local\.json', r'guard_tools\.py']
NAME_RX = re.compile(r'(?<![\w.-])(?:%s)(?![\w.-])' % '|'.join(PROTECTED + BASENAMES))
# a protected path for the file tools: one of PROTECTED at the end of the path, starting at a
# path boundary (so tools/status.py is protected, tools/xstatus.py and myconfig.ini are not)
PATH_RX = re.compile(r'(?:^|/)(?:%s)$' % '|'.join(PROTECTED))

WRITERS = re.compile('|'.join([
    r'\bsed\b[^|;&]*\s-i', r'\bperl\b[^|;&]*\s-i', r'\btee\b', r'\bdd\b',
    # truncate only as a command word (start of the command, after a separator, xargs, sudo, cmd /c)
    r'(?:^|[;&|(\n]\s*|\bxargs\s+|\bsudo\s+|\bcmd\s+/c\s+)truncate(?=\s|$)',
    r'\bcp\b', r'\bmv\b', r'\brm\b', r'\bdel\b', r'\bcopy\b', r'\bmove\b', r'\bren(ame)?\b',
    r'\bln\b', r'\binstall\b', r'\bpatch\b', r'\bgit\s+(checkout|restore|apply|reset|mv|rm)\b',
    r'\bgit\s+stash\b(?!\s+(?:list|show)\b)',          # git stash list / show only read
    r'set-content', r'add-content', r'out-file', r'clear-content', r'copy-item', r'move-item',
    r'remove-item', r'rename-item', r'new-item', r'\[io\.file\]', r'writealltext', r'writeallbytes',
    r'write_text', r'write_bytes', r'\.write\s*\(', r'shutil', r'os\.(replace|rename|remove|unlink)',
    r'\bpathlib\b', r'\bfs\.', r'writefile',
]))
OPEN_CALL = re.compile(r'\bopen\s*\(')
STR_LIT = re.compile(r'''^[rbuf]*(['"])(.*)\1$''', re.S)
MODE_KW = re.compile(r'^mode\s*=\s*(.*)$', re.S)
KWARG = re.compile(r'^\w+\s*=(?!=)')


def _open_args(cmd, start):
    """Top-level arguments of the call whose '(' ends at cmd[start-1], or None when the call
    is not closed. Quotes and nested brackets are skipped."""
    args, cur, depth, q, i = [], '', 0, None, start
    while i < len(cmd):
        c = cmd[i]
        if q:
            cur += c
            if c == q:
                q = None
        elif c in '\'"':
            q = c
            cur += c
        elif c in '([{':
            depth += 1
            cur += c
        elif c in ')]}':
            if depth == 0:
                if cur.strip() or args:
                    args.append(cur.strip())
                return args
            depth -= 1
            cur += c
        elif c == ',' and depth == 0:
            args.append(cur.strip())
            cur = ''
        else:
            cur += c
        i += 1
    return None


def _writing_mode(value):
    """A mode argument writes unless it is a plain string literal without w, a, x, + or >."""
    m = STR_LIT.match(value.strip())
    if not m:
        return True                                   # a variable or expression: assume a write
    return bool(re.search(r'[wax+>]', m.group(2)))


def open_writes(cmd):
    """True when some open(...) call in cmd opens for writing: its mode (second positional
    argument or mode=) contains w, a, x or +, or is not a plain string literal, or the call
    cannot be parsed. open(path), open(path, 'r'/'rb'), open(path, newline='') only read."""
    for m in OPEN_CALL.finditer(cmd):
        args = _open_args(cmd, m.end())
        if args is None:
            return True
        mode = None
        for k, a in enumerate(args[1:], 1):
            kw = MODE_KW.match(a)
            if kw:
                mode = kw.group(1)
            elif k == 1 and not KWARG.match(a):
                mode = a
        if mode is not None and _writing_mode(mode):
            return True
    return False
REDIRECT = re.compile(r'>\s*["\']?[^\s"\'|;&]*?(?:%s)' % '|'.join(PROTECTED + BASENAMES))


def norm(s):
    return s.replace('\\', '/').lower()


def block(msg):
    sys.stderr.write('BLOCKED by .claude/hooks/guard_tools.py: %s\n'
                     'The verification tools and data/verified.csv are locked; the user lifts the '
                     'block in .claude/settings.json when the tools should change.\n' % msg)
    sys.exit(2)


def main():
    raw = sys.stdin.read()
    try:
        data = json.loads(raw)
    except Exception:
        # fail closed only when the unreadable input mentions a protected file
        if NAME_RX.search(norm(raw)):
            block('could not parse the hook input, and it mentions a protected file')
        return 0
    tool = data.get('tool_name', '')
    ti = data.get('tool_input', {}) or {}
    if tool in ('Edit', 'Write', 'MultiEdit', 'NotebookEdit'):
        path = norm(ti.get('file_path') or ti.get('notebook_path') or '')
        if PATH_RX.search(path):
            block('%s on a protected file (%s)' % (tool, path))
        return 0
    if tool in ('Bash', 'PowerShell'):
        cmd = norm(ti.get('command', ''))
        if not NAME_RX.search(cmd):
            return 0
        if REDIRECT.search(cmd):
            block('redirection into a protected file')
        if WRITERS.search(cmd) or open_writes(cmd):
            block('command names a protected file and contains a write/move/delete operation')
    return 0


if __name__ == '__main__':
    sys.exit(main())
