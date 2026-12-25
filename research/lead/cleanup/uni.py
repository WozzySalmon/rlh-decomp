"""uni.py: compile every file as it is and with `struct X *' and `X *' made one type; which files' code changes"""
sys=__import__('sys'); sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from tv import *
from tv import _D,_SN
import glob,collections
def cpp(f,d):
    r=subprocess.run([_D,'-lang-c','-I'+ROOT+'/include','-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',f,'-o',d+'/a.i'],capture_output=True); return open(d+'/a.i').read()
def cc_i(i,cxx,d):
    f='a.cc' if cxx else 'b.i'; open(f'{d}/{f}','w').write('extern "C" {\n'+i+'\n}\n' if cxx else i)
    if os.path.exists(d+'/a.s'): os.remove(d+'/a.s')
    r=subprocess.run([ROOT+'/compilers/wibo',_SN+('/cc1plus.exe' if cxx else '/cc1.exe'),f,'-O2','-G8','-quiet',*(['-fno-exceptions','-fno-rtti'] if cxx else []),'-o','a.s'],cwd=d,capture_output=True,text=True,errors='replace',timeout=60)
    if r.returncode: return None,r.stderr[-200:]
    return keep(open(d+'/a.s').read()),''
def unify(i):
    names=[m for m in re.findall(r'\btypedef\s+struct\s+(\w+)\s*\{',i)]
    X=set()
    # typedef struct X { ... } X;  ->  struct X { ... };
    out=[];p=0
    for m in re.finditer(r'\btypedef\s+struct\s+(\w+)\s*\{',i):
        d=0;k=m.end()-1
        while True:
            c=i[k]
            if c=='{': d+=1
            elif c=='}':
                d-=1
                if d==0: break
            elif c=='"':
                k=i.index('"',k+1)
            k+=1
        t=re.match(r'\}\s*((?:__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)\s*)*)(\w+)\s*;',i[k:])
        if t and t.group(2)==m.group(1) and m.start()>=p:
            out.append(i[p:m.start()]+f'struct {m.group(1)} {{'+i[m.end():k+1]+' '+t.group(1)+';'); p=k+t.end(); X.add(m.group(1))
    out.append(i[p:]); j=''.join(out)
    for m in re.findall(r'\btypedef\s+struct\s+(\w+)\s+(\w+)\s*;',j):
        if m[0]==m[1]: j=re.sub(r'\btypedef\s+struct\s+'+m[0]+r'\s+'+m[1]+r'\s*;','',j,count=1); X.add(m[0])
    if X: j=re.sub(r'\bstruct\s+('+'|'.join(sorted(X,key=len,reverse=True))+r')\b(?!\s*\{)',r'\1',j)
    return ''.join(f'typedef struct {x} {x};\n' for x in sorted(X))+j
def job(f):
    with tempfile.TemporaryDirectory(dir='/dev/shm') as d:
        i=cpp(f,d); cxx=bool(CXX.search(open(f).read())); a,e=cc_i(i,cxx,d); b,e2=cc_i(unify(i),cxx,d)
        return os.path.basename(f)[:-2],cxx,None if b is None else a==b,e2,(dist(a,b) if a and b else 0)
if __name__=='__main__':
    fs=sys.argv[1:] or sorted(glob.glob(ROOT+'/src/*.c'))
    with ThreadPoolExecutor(22) as ex: R=list(ex.map(job,fs))
    print(collections.Counter((r[1],r[2]) for r in R)); print([r[3] for r in R if r[2] is None][:3])
    ch=[r for r in R if r[2] is False]; print(len(ch)); print(' '.join(f'{r[0]}:{r[4]}' for r in ch)); json=__import__('json'); json.dump([r[0] for r in ch],open('/tmp/rlh-cleanup/uni.json','w'))
