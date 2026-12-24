"""land(name, variant tag, address, why, description, message): put a matching variant in src/, re-check it there, commit it."""
import subprocess,textwrap,sys,re
from tryv import ROOT,S,ENV
def header(name,addr,why,desc):
    a=f'{name} {addr}: byte for byte the original\'s (match_check.py: MATCH, 2026-12-23, since {why}).'
    out=[]
    for i,p in enumerate([a]+[q for q in desc.split('\n') if q.strip()]): out+=textwrap.wrap(p,114,break_long_words=False,break_on_hyphens=False)
    return '/* '+'\n * '.join(out)+' */\n'
def land(name,tag,addr,why,desc,was):
    t=open(f'{S}/{name}/{tag}/{name}.c').read(); assert t.startswith('/*')
    t=header(name,addr,why,desc)+t[t.index('*/')+2:].lstrip('\n'); p=f'src/{name}.c'; old=open(f'{ROOT}/{p}').read()
    open(f'{ROOT}/{p}','w').write(t)
    r=subprocess.run([sys.executable,'scripts/match_check.py',p],cwd=ROOT,env=ENV,capture_output=True,text=True); o=r.stdout+r.stderr
    lines=[l for l in o.split('\n') if re.match(r'src/\S+\.c: \w+: ',l)]
    if not lines or not all(': MATCH' in l for l in lines) or 'BROKEN' in o: open(f'{ROOT}/{p}','w').write(old); print('REVERTED',name,o[-300:]); return
    subprocess.run(['git','commit','-q','-m',f'{name} MATCH ({was} -> 0 words): {why}','-m','Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>','--',p],cwd=ROOT,check=True)
    print('landed',name,lines[0][-60:])
def old(name):
    t=open(f'{ROOT}/src/{name}.c').read(); h=t[2:t.index('*/')]
    return re.sub(r'\s*\n \* ?',' ',h).strip()
def keep(name,tag,start,why,drop=()):
    """land(), keeping the old description from the words START on (DROP: sentences about the old mismatch)."""
    h=old(name); addr=re.match(r'\w+ (0x\w+)',h)[1]; was=int(re.search(r'NO MATCH, (\d+) word',h)[1]); d=h[h.index(start):]
    for a,b in drop: assert a in d,a; d=d.replace(a,b)
    land(name,tag,addr,why,d,was)
def raw(name,tag,start,why,drop=()):
    """keep(), but the description's own lines stay as they are (tables)."""
    global header
    t=open(f'{ROOT}/src/{name}.c').read(); h=t[2:t.index('*/')]; i=h.index(start); addr=re.match(r'\s*\w+ (0x\w+)',h)[1]
    was=int(re.search(r'NO\s+(?:\*\s+)?MATCH, (\d+)',h)[1]); d=h[i:].rstrip()
    for a,b in drop: assert a in d,a; d=d.replace(a,b)
    first=header(name,addr,why,'')
    o=header
    header=lambda *a: first[:first.rindex(' */')]+'\n * '+d+' */\n'
    try: land(name,tag,addr,why,'',was)
    finally: header=o
def first(name,tag,why,was,start=None,drop=()):
    """a file with no verdict line yet: the description after 'name 0xaddr:'"""
    h=old(name); m=re.match(r'\w+ (0x\w+):?\s*',h); d=h[m.end():] if start is None else h[h.index(start):]
    for a,b in drop: assert a in d,a; d=d.replace(a,b)
    land(name,tag,m[1],why,d[0].upper()+d[1:],was)
