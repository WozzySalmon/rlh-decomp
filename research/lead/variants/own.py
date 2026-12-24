"""own.py NAME TAG WAS "why": land a MATCH variant that carries its own new description in its header"""
import sys,textwrap,re,subprocess
from tryv import *
n,tag,was,why=sys.argv[1:5]; p=f'{ROOT}/src/{n}.c'
t=open(f'{S}/{n}/{tag}/{n}.c').read(); assert one((n,'ownfin'),t)[1].startswith('MATCH')
m=re.match(r'/\* (\w+ 0x\w+): ',t); d=t[m.end():]
f='/* '+'\n * '.join(textwrap.wrap(f'{m[1]}: byte for byte the original\'s (match_check.py: MATCH, 2026-12-24, {why}).',114,break_long_words=False,break_on_hyphens=False))+'\n * '+d[0].upper()+d[1:]
open(p,'w').write(f)
b=subprocess.run([sys.executable,'scripts/match_check.py',f'src/{n}.c'],cwd=ROOT,env=ENV,capture_output=True,text=True).stdout; print(b.strip()[-120:]); assert ': MATCH' in b
subprocess.run(['git','commit','-qm',f'{n} MATCH ({was} -> 0 words): {why}\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>','--',f'src/{n}.c'],cwd=ROOT,check=True); print(subprocess.run(['./post.sh',n],capture_output=True,text=True).stdout)
