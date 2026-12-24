"""tidy.py FILE.c [...]: remove file-local inline helpers nothing calls and top-level locals GCC says are unused, keeping only
changes after which match_check.py still says MATCH (2026-12-23)."""
import re
import subprocess
import sys
import tempfile
from glob import glob
from tryv import ENV, ROOT

CPP, CC1 = (sorted(glob(f'{ROOT}/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/*/{x}'))[0] for x in ('cpp', 'cc1'))
HELPER = re.compile(r'(?:/\*(?:(?!\*/).)*\*/\n)?static (?:__inline__|inline) [^\n;]*?(\w+)\([^{;]*\)\n\{\n.*?\n\}\n\n?', re.S)


def matches(path):
    r = subprocess.run([sys.executable, 'scripts/match_check.py', path], cwd=ROOT, env=ENV, capture_output=True, text=True)
    lines = [l for l in (r.stdout + r.stderr).split('\n') if re.match(r'\S+\.c: \w+: ', l)]
    return bool(lines) and all(': MATCH' in l for l in lines)


def unused(path):
    with tempfile.TemporaryDirectory() as d:
        subprocess.run([CPP, '-lang-c', f'-I{ROOT}/include', '-D__GNUC__=2', '-D__GNUC_MINOR__=9', '-D__mips__', '-D__R5900__', path, '-o', d + '/x.i'], check=True)
        r = subprocess.run([CC1, '-quiet', '-O2', '-G8', '-Wunused', d + '/x.i', '-o', d + '/x.s'], capture_output=True, text=True)
    return [(int(m[1]), m[2]) for m in re.finditer(r'\.c:(\d+): warning: unused variable `(\w+)', r.stderr)]


for path in sys.argv[1:]:
    old = text = open(path).read()
    while True:
        gone = next((m for m in HELPER.finditer(text) if len(re.findall(r'\b%s\b' % m[1], text[text.index('*/'):])) - len(re.findall(r'\b%s\b' % m[1], (re.match(r'/\*.*?\*/', m[0], re.S) or [''])[0])) == 1), None)
        if not gone:
            break
        text = text[:gone.start()] + text[gone.end():]
    open(path, 'w').write(text)
    if text != old and not matches(path):
        text = old
        open(path, 'w').write(old)
    helpers = text
    for line, name in sorted(unused(path), reverse=True):
        lines = text.split('\n')
        s = lines[line - 1]
        t = re.sub(r'(?:(?<=[\w*]) \*?%s(?=;)|\*?%s, |, \*?%s(?=[,;]))' % (name, name, name), '', s, count=1)
        lines[line - 1:line] = [] if re.fullmatch(r'\s*[\w ]+\*?;?\s*(?:/\*.*\*/)?', t) else [t]
        text = '\n'.join(lines)
    open(path, 'w').write(text)
    if text != helpers and not matches(path):   # a local the frame needs: only the helpers go
        text = helpers
        open(path, 'w').write(text)
    if text != old:
        print(path, len(old) - len(text), 'characters less')
