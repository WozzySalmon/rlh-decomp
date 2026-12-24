"""porder.py: try parameter orders of a function against its definition and every caller. order_test(fn, header, letters, orders, extra={name:text})"""
import re,shutil,glob
from tryv import *
from al import aone
def split(a):
    o=[];d=0;c=''
    for ch in a:
        if ch in'([{':d+=1
        if ch in')]}':d-=1
        if ch==',' and d==0: o.append(c.strip());c=''
        else: c+=ch
    return o+[c.strip()]
def calls(x,fn):
    """(start,end,args) of each fn(...)"""
    for m in re.finditer(r'\b%s\('%fn,x):
        d=1;j=m.end()
        while d: 
            d+= {'(':1,')':-1}.get(x[j],0); j+=1
        yield m.end(),j-1,x[m.end():j-1]
def conv(x,fn,old,new,skip=0):
    i=x.index('*/') if skip else 0
    out=x;ls=[c for c in calls(x,fn) if c[0]>i]
    for s,e,a in reversed(ls):
        p=split(a)
        if len(p)!=len(old): continue
        d=dict(zip(old,p)); out=out[:s]+', '.join(d[c] for c in new)+out[e:]
    return out
def callers(fn): return [os.path.basename(p)[:-2] for p in glob.glob(ROOT+'/src/*.c') if re.search(r'\b%s\('%fn,open(p).read()[open(p).read().index('*/'):])]
def order_test(fn,header,letters,orders,extra={},only=None,width=5):
    inc=ROOT+'/include'; H=open(f'{inc}/{header}').read(); FN={n:src(n) for n in (only or callers(fn))}; FN.update(extra)
    print('files:',' '.join(FN))
    def go(o):
        d=S+f'/inc_{fn}_{o}'; shutil.rmtree(d,ignore_errors=True); shutil.copytree(inc,d); open(f'{d}/{header}','w').write(conv(H,fn,letters,o)); r=[]
        for n,x in FN.items():
            x=re.sub(r'#include "(\w+\.h)"',lambda m:f'#include "{d}/{m[1]}"',conv(x,fn,letters,o,1)); k,al,ip,v=aone((n,f'po_{o}'),x); r.append('M' if v.startswith('MATCH') else str(al) if al<9999 else v[-60:])
        shutil.rmtree(d); return o,r
    with ThreadPoolExecutor(width) as ex:
        for o,r in ex.map(go,orders): print(o,' '.join(r))
