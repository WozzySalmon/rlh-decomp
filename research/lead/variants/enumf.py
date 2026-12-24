"""enumf.py [-t TYPE,...] NAME...: does another type for one 4-byte field or global bring NAME closer? For each int (or unsigned
int, or float-less word) field and global the file uses, a copy of include/ with that one's type changed (an enum by default: a type of
its own, so the compiler may move its loads and stores past an int's), and match_check.py on the file with it."""
import sys,os,re,subprocess,shutil,glob
from concurrent.futures import ThreadPoolExecutor
from tryv import ROOT,ENV
W=os.path.abspath('enumf'); CH='py'
KIND={'enum':'enum AnyE','ptr':'void *','uint':'unsigned int','int':'int','long4':'unsigned','short':None}
HS={os.path.basename(p):open(p).read() for p in glob.glob(ROOT+'/include/*.h')}
RLH=HS['rlh.h'].replace('#define RLH_H\n','#define RLH_H\nenum AnyE { ANY_E0, ANY_E1 = 100000 };\n',1)
FLD=re.compile(r'^(?P<pre>[ \t]*(?:extern )?)(?P<ty>int|unsigned int|unsigned|enum \w+|\w+ \*|\w+) (?P<name>\w+)(?P<post>(?:\[[^\]]*\])*(?: AT(?:_ABS)?\([^)]*\))?;)',re.M)
def cands(text):
    use=set(re.findall(r'\b[A-Za-z_]\w+\b',text)); out=[]
    for h,t in HS.items():
        for m in FLD.finditer(t):
            if m['name'] in use and m['ty'] in ('int','unsigned int','unsigned'): out.append((h,m.start(),m))
    for m in FLD.finditer(text):
        if m['ty'] in ('int','unsigned int','unsigned') and (m['pre'].strip()=='extern' or in_struct(text,m.start())): out.append((None,m.start(),m))
    return out
def in_struct(t,i):
    a=t.rfind('struct',0,i); u=t.rfind('union',0,i); a=max(a,u)
    return a>=0 and t.count('{',a,i)>t.count('}',a,i) and '(' not in t[a:t.index('{',a)]
def sub(t,m,ty): return t[:m.start()]+m['pre']+KIND[ty]+' '+m['name']+m['post']+t[m.end():]
def check(n,text,tag,hdr=None,ht=None,extra=None):
    d=f'{W}/{n}/{tag}'; shutil.rmtree(d,ignore_errors=True); os.makedirs(d+'/inc')
    for h in HS: os.symlink(f'{ROOT}/include/{h}',f'{d}/inc/{h}')
    os.remove(d+'/inc/rlh.h'); open(d+'/inc/rlh.h','w').write(RLH)
    if hdr: 
        os.remove(f'{d}/inc/{hdr}'); open(f'{d}/inc/{hdr}','w').write(ht)
    open(f'{d}/{n}.c','w').write(text)
    r=subprocess.run([sys.executable,'scripts/match_check.py','-j','1',f'{d}/{n}.c'],cwd=ROOT,env=dict(ENV,RLH_INCLUDE=d+'/inc'),capture_output=True,text=True)
    o=r.stdout; m=re.search(r'NO MATCH \((\d+)',o); shutil.rmtree(d,ignore_errors=True)
    return 0 if ': MATCH' in o else int(m[1]) if m else (0.5 if 'WRONG ADDRESS' in o else 9999)
def jobs(n,text,tys):
    J=[]
    for k,(h,_,m) in enumerate(cands(text)):
        for ty in tys:
            if KIND[ty]==m['ty']: continue
            J.append((n,f'{k}{ty}',(h or 'file')+' '+m['name'],text if h else sub(text,m,ty),h,sub(HS[h],m,ty) if h else None))
    return J
if __name__=='__main__':
    a=sys.argv[1:]; tys=['enum']
    if a[0]=='-t': tys=a[1].split(','); a=a[2:]
    T={}
    for n in a:
        p=n if n.endswith('.c') else f'{ROOT}/src/{n}.c'; T[os.path.basename(p)[:-2]]=open(p).read()
    J=[j for n,t in T.items() for j in jobs(n,t,tys)]
    with ThreadPoolExecutor(24) as ex:
        base=dict(zip(T,ex.map(lambda nt:check(nt[0],nt[1],'base'),T.items())))
        R=list(ex.map(lambda j:check(j[0],j[3],j[1],j[4],j[5]),J))
    print(len(J),'variants')
    for n in T:
        r=sorted((x,j[2],j[1]) for x,j in zip(R,J) if j[0]==n)
        print(n,base[n],'|',len(r),'|',*(f'{x}:{f}({t})' for x,f,t in r[:4] if x<=base[n]+0 and x!=base[n]))
