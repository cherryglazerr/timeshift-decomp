r"""PreToolUse hook: block changes to the verification tools and their records.

Permission deny rules in .claude/settings.json cover the built-in file tools and the shell
commands Claude Code recognises (redirections, sed, tee). This hook adds a check for
Bash/PowerShell commands that name a protected file together with anything that can write,
move or delete it (python open(), Set-Content, cp/mv/rm, git checkout, ...), and repeats
the file-tool check for Edit/Write/NotebookEdit.

Running a protected tool (python tools\verify.py ...) and reading one are allowed.
Exit 2 with a message on stderr blocks the call. To change the tools, the user removes
this hook and the deny rules from .claude/settings.json.
"""
import json, re, sys

PROTECTED = [
    r'tools/verify\.py', r'tools/matchcheck\.py', r'tools/ltcgcheck\.py', r'tools/tslib\.py',
    r'tools/match\.py', r'tools/reverify\.py', r'data/verified\.csv',
    r'\.claude/settings\.json', r'\.claude/hooks/guard_tools\.py',
]
# basenames too, for commands run from inside tools/ or data/
BASENAMES = [r'verify\.py', r'matchcheck\.py', r'ltcgcheck\.py', r'tslib\.py', r'match\.py',
             r'reverify\.py', r'verified\.csv', r'guard_tools\.py']
NAME_RX = re.compile(r'(?<![\w.-])(?:%s)(?![\w.-])' % '|'.join(PROTECTED + BASENAMES))

WRITERS = re.compile('|'.join([
    r'\bsed\b[^|;&]*\s-i', r'\bperl\b[^|;&]*\s-i', r'\btee\b', r'\btruncate\b', r'\bdd\b',
    r'\bcp\b', r'\bmv\b', r'\brm\b', r'\bdel\b', r'\bcopy\b', r'\bmove\b', r'\bren(ame)?\b',
    r'\bln\b', r'\binstall\b', r'\bpatch\b', r'\bgit\s+(checkout|restore|apply|reset|stash|mv|rm)\b',
    r'set-content', r'add-content', r'out-file', r'clear-content', r'copy-item', r'move-item',
    r'remove-item', r'rename-item', r'new-item', r'\[io\.file\]', r'writealltext', r'writeallbytes',
    r'\bopen\s*\(', r'write_text', r'write_bytes', r'\.write\s*\(', r'shutil', r'os\.(replace|rename|remove|unlink)',
    r'\bpathlib\b', r'\bfs\.', r'writefile',
]))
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
        if NAME_RX.search(path) and any(re.search(p + '$', path) for p in PROTECTED):
            block('%s on a protected file (%s)' % (tool, path))
        return 0
    if tool in ('Bash', 'PowerShell'):
        cmd = norm(ti.get('command', ''))
        if not NAME_RX.search(cmd):
            return 0
        if REDIRECT.search(cmd):
            block('redirection into a protected file')
        if WRITERS.search(cmd):
            block('command names a protected file and contains a write/move/delete operation')
    return 0


if __name__ == '__main__':
    sys.exit(main())
