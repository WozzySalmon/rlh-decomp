"""near.py NAME TAG "what is left": put a closer attempt that doesn't match yet in src/, marked UNCHECKED, and commit it."""
import sys,textwrap,re,subprocess
from tryv import *
n,tag,left=sys.argv[1:4]
p=f'{ROOT}/src/{n}.c'; old=open(p).read(); h=old[:old.index('*/')+2]
b=subprocess.run([sys.executable,'scripts/match_check.py',f'src/{n}.c'],cwd=ROOT,env=ENV,capture_output=True,text=True).stdout; was=re.search(r'\((\d+) word',b)[1]
t=open(f'{S}/{n}/{tag}/{n}.c').read(); r=one((n,'near'),t)[1]; m=re.match(r'NO MATCH \((\d+) word\(s\) differ, ours (\d+) words, original (\d+)',r); print(was,'->',r)
assert int(m[1])<int(was)
a=re.match(r'/\* \w+ (0x\w+)',h)[1]
d=re.sub(r'^/\* \w+ 0x\w+:\s*','',h); d=re.sub(r'^UNCHECKED \(match_check\.py: NO MATCH.*?\)\.\s*(\n \* )?','',d,flags=re.S)
f='/* '+'\n * '.join(textwrap.wrap(f'{n} {a}: UNCHECKED (match_check.py: NO MATCH, {m[1]} words differ, ours {m[2]} words, original {m[3]}; {left}).',114,break_long_words=False,break_on_hyphens=False))+'\n * '+d[0].upper()+d[1:]
open(p,'w').write(f+t[t.index('*/')+2:])
b=subprocess.run([sys.executable,'scripts/match_check.py',f'src/{n}.c'],cwd=ROOT,env=ENV,capture_output=True,text=True).stdout; print(b.strip().split('\n')[0]); assert f'({m[1]} word' in b
subprocess.run(['git','commit','-qm',f'{n}: {was} -> {m[1]} words off: {left}\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>','--',f'src/{n}.c'],cwd=ROOT,check=True); subprocess.run(['git','push','-q'],cwd=ROOT)
