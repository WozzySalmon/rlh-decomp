"""hty.py LO HI [WIDTH]: for every near miss, read or write one memory word at a time with another type (int field that is a pointer,
a field read outside its struct), greedy, mixed with neighbour swaps; keeps improvements in htyout/"""
from hc import *
from mut import fnbody
LV=re.compile(r'(?<![\w>.&*\)])((?:\w+(?:\[[^\[\]\n]*\])?)(?:(?:->|\.)\w+(?:\[[^\[\]\n]*\])?)+|PD\([^()]*\)|FIELD\([^()]*\))(?!\w|\(|->|\.|\[)')
def tvars(n,t):
    r=fnbody(t,n)
    if not r: return {}
    a,z=r; b=t[a:z]; out={}
    G=set(re.findall(r'OWN\(0x\w+, [^;]*?(\w+)\);',t))
    occ=[(m.start(),m.end()) for m in LV.finditer(b)]
    if G: occ+=[(m.start(),m.end()) for m in re.finditer(r'(?<![\w>.&])(%s)\b(?!\s*[\[(.]|->)'%'|'.join(G),b)]
    for i,(s,e) in enumerate(sorted(occ)):
        x=b[s:e]; ls=b.rfind('\n',0,s)+1
        if b[ls:s].lstrip().startswith(('*','/*')): continue
        rest=b[e:]; m=re.match(r'\s*=(?!=)\s*([^;\n]+);',rest)
        for k,T in (('v','void *'),('i','int'),('s',None),('c','char *')):
            if m and b[ls:s].strip()=='':
                ty=T or f'__typeof__({x})'
                out[f't{i}{k}']=t[:a]+b[:s]+f'*({ty} *)&{x} = ({ty})({m[1]});'+rest[m.end():]+t[z:]
            elif not re.match(r'\s*(?:[-+*/|&^]|<<|>>)?=(?!=)|\+\+|--',rest) and not b[:s].rstrip().endswith(('++','--','&')) :
                ty=T or f'__typeof__({x})'
                out[f't{i}{k}']=t[:a]+b[:s]+f'((__typeof__({x}))*({ty} *)&{x})'+rest+t[z:]
    return out
if __name__=='__main__':
    lo,hi=int(sys.argv[1]),int(sys.argv[2]); L=[]
    for l in open(ROOT+'/build/status.tsv').read().split('\n')[1:]:
        c=l.split('\t')
        if len(c)>7 and c[6].isdigit() and int(c[6])>0 and lo<=int(c[7])<=hi and os.path.exists(f'{ROOT}/src/{c[1]}.c') and 'UNCHECKED' in src(c[1])[:300]: L.append((int(c[7]),c[1]))
    from concurrent.futures import as_completed
    def go1(n):
        t=src(n); q=f'{ROOT}/research/lead/nearstart/search/{n}.c'
        b=aone((n,'hyb'),t); best=(b[1]+b[2],b[2])
        if os.path.exists(q):
            b2=aone((n,'hyc'),open(q).read())
            if (b2[1]+b2[2],b2[2])<best and not b2[3].startswith('MATCH'): best=(b2[1]+b2[2],b2[2]); t=open(q).read()
        log=[best]
        for r in range(6):
            V=tvars(n,t)
            if len(t)<9000: V.update(dict(list(variants(n,t,500).items())))
            f={}
            for k,x in V.items():
                h=cc((n,'y'+k if isinstance(k,str) else 'y'+str(k[1])),x)[1]
                if not h.startswith('ERR'): f.setdefault(h,k)
            rs=sorted((aone((n,'y'+(k if isinstance(k,str) else str(k[1]))),V[k]) +(k,) for k in f.values()),key=lambda x:(x[1]+x[2],x[2]))
            if not rs or (rs[0][1]+rs[0][2],rs[0][2])>=best: break
            best=(rs[0][1]+rs[0][2],rs[0][2]); t=V[rs[0][4]]; open(f'htyout/{n}.c','w').write(t); log.append((str(rs[0][4]),rs[0][1],rs[0][2]))
            if rs[0][3].startswith('MATCH'): return n,log,'*** MATCH'
        return n,log,''
    os.makedirs('htyout',exist_ok=True); L.sort(); print(len(L),[n for _,n in L],flush=True)
    with ThreadPoolExecutor(int(sys.argv[3]) if len(sys.argv)>3 else 20) as ex:
        for f in as_completed([ex.submit(go1,n) for _,n in L]):
            try: n,log,m=f.result(); print(m,n,log,flush=True)
            except Exception as e: print('ERR',repr(e)[:200],flush=True)
