"""rett.py LO HI: for each near miss, declare each function it calls only as a statement as returning nothing (and, where it is void, an int)"""
import sys,shutil,glob
from mut import *
from al import aone
H={os.path.basename(p):open(p).read() for p in glob.glob(ROOT+'/include/*.h')}
P={}
for h,t in H.items():
    for m in re.finditer(r'^((?:extern )?(?:const |unsigned |struct )*\w+(?: \*+| ))(\w+)\(([^;{}]*)\)([^;{}]*);',t,re.M):
        if m[1].split()[0] not in('return','typedef','static'): P.setdefault(m[2],(h,m[1],m[0]))
def go(n):
    try: t=src(n)
    except OSError: return n,None,[]
    fb=fnbody(t,n)
    if not fb: return n,None,[]
    b=t[fb[0]:fb[1]]; base=aone((n,'rt0'),t); V={}
    st=set(re.findall(r'^\s*(?:\w+ = )?()?',b)) and set(m for m in re.findall(r'^\s*(\w+)\(',b,re.M))
    used=set(re.findall(r'[=(,!&|?:<>+\-*/] *(\w+)\(',b))|set(re.findall(r'return \(?(\w+)\(',b))
    for f in st-used:
        if f in P:
            h,ty,d=P[f]; new='int ' if ty.strip()=='void' else 'void '
            V[f]=(h,d,new+d[len(ty):])
    out=[]
    for f,(h,d,nd) in V.items():
        dd=S+f'/inc_rt_{n}_{f}'; shutil.rmtree(dd,ignore_errors=True); shutil.copytree(ROOT+'/include',dd); open(f'{dd}/{h}','w').write(H[h].replace(d,nd))
        x=re.sub(r'#include "(\w+\.h)"',lambda m:f'#include "{dd}/{m[1]}"',t); r=aone((n,'rt_'+f),x); shutil.rmtree(dd)
        if (r[1]+r[2],r[2])<(base[1]+base[2],base[2]) or r[3].startswith('MATCH'): out.append((f,nd.split()[0],r[1],r[2],r[3][:14]))
    return n,(base[1],base[2]),out
if __name__=='__main__':
    lo,hi=int(sys.argv[1]),int(sys.argv[2]); L=[l.split()[3] for l in open('rank.txt') if lo<=int(l.split()[1])<=hi]
    with ThreadPoolExecutor(18) as ex:
        for n,b,o in ex.map(go,L):
            if o: print(n,b,o,flush=True)
