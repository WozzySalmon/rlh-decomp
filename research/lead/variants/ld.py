"""ld.py: land(name, body_text, was, why, desc=None): writes src/NAME.c with a MATCH header, checks, commits, pushes.
desc: the description after the verdict (default: the text's own header from the marker on)"""
import textwrap,sys
from tryv import *
DATE='2026-12-24'
def header(n,addr,why,desc):
    if desc.startswith('RAW'): return '/* '+'\n * '.join(textwrap.wrap(f"{n} {addr}: byte for byte the original's (match_check.py: MATCH, {DATE}, {why}).",114,break_long_words=False,break_on_hyphens=False)+desc[3:].strip('\n').split('\n'))+' */'
    return '/* '+'\n * '.join(textwrap.wrap(f"{n} {addr}: byte for byte the original's (match_check.py: MATCH, {DATE}, {why}).",114,break_long_words=False,break_on_hyphens=False)+textwrap.wrap(' '.join(re.sub(r'^\s*\*\s?','',l) for l in desc.split('\n')),114,break_long_words=False,break_on_hyphens=False))+' */'
def land(n,text,was,why,desc,commit=True):
    addr=re.search(re.escape(n)+r' (0x[0-9a-f]+)',text)[1]; i=text.index('*/')+2
    p=f'{ROOT}/src/{n}.c'; old=open(p).read(); open(p,'w').write(header(n,addr,why,desc)+text[i:])
    o=subprocess.run([sys.executable,'scripts/match_check.py',f'src/{n}.c'],cwd=ROOT,env=ENV,capture_output=True,text=True).stdout.strip(); print(o[-130:])
    if ': MATCH' not in o: open(p,'w').write(old); print('NOT LANDED'); return
    if not commit: return
    subprocess.run(['git','commit','-qm',f'{n} MATCH ({was} -> 0 words): {why}\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>','--',f'src/{n}.c'],cwd=ROOT,check=True)
    print(subprocess.run([f'{os.path.dirname(os.path.abspath(__file__))}/post.sh',n],capture_output=True,text=True).stdout.strip())
