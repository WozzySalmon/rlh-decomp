sys=__import__('sys'); sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from helpers import *
import shutil
from tv import _D,_SN
def asmi(t,inc,cxx=None):
    with tempfile.TemporaryDirectory(dir='/dev/shm') as d:
        open(d+'/a.c','w').write(t)
        r=subprocess.run([_D,'-lang-c','-I'+inc,'-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',d+'/a.c','-o',d+'/a.i'],capture_output=True,text=True)
        if r.returncode: return None,r.stderr[-200:]
        cxx=CXX.search(t); f='a.i'; x=open(d+'/a.i').read()
        if cxx: f='a.cc'; open(d+'/a.cc','w').write('extern "C" {\n'+x+'\n}\n')
        r=subprocess.run([ROOT+'/compilers/wibo',_SN+('/cc1plus.exe' if cxx else '/cc1.exe'),f,'-O2','-G8','-quiet','-Werror-implicit-function-declaration',*(['-fno-exceptions','-fno-rtti'] if cxx else []),'-o','a.s'],cwd=d,capture_output=True,text=True,errors='replace',timeout=60)
        if r.returncode: return None,(r.stderr+r.stdout)[-300:]
        q='\n'.join(l for l in open(d+'/a.s').read().split('\n') if not l.lstrip().startswith(('.file','#'))); num={}
        return re.sub(r'\$(L|LC|LM|LFE|LFB|Lb|Le|LBB|LBE)(\d+)\b',lambda m:'$'+m[1]+str(num.setdefault(m[0],len(num))),q),x
def convert(t,skip=()):
    """(new text, {old name: new name})"""
    M={};cut=[]
    for m in FN.finditer(t):
        k=norm(m[2],m[4],m[5]); n=KEY.get(k)
        if n and m[3] not in skip: M[m[3]]=n; cut.append(m)
        elif m[3] in NAMES: M[m[3]]=m[3]+'_here'
    if not cut: return t,M
    o=t
    for m in reversed(cut):
        # a comment above a helper that names something else the file keeps stays
        pre=m[1]; o=o[:m.start()]+('' if not pre or pre.count('\n')<4 else pre)+o[m.end():]
    if M: o=re.sub(r'\b('+'|'.join(sorted(map(re.escape,M),key=len,reverse=True))+r')\b(?=\()',lambda q:M[q[1]],o)
    return re.sub(r'\n{3,}','\n\n',o),M
def addinc(t):
    L=list(re.finditer(r'^#include "[^"]+"\n',t,re.M)); i=L[-1].end() if L else t.index('*/')+3
    return t[:i]+'#include "maths.h"\n'+t[i:]
def job(f):
    t=open(f).read(); base=os.path.basename(f)[:-2]; w,x=asmi(t,ROOT+'/include')
    if w is None: return base,'BASE '+x,None,0
    n,M=convert(t); extra=()
    for step in range(3):
        a,x=asmi(n,INC)
        if a is None and step==0:
            n=addinc(n); a,x=asmi(n,INC)
        if a==w: return base,'ok' if n!=t else 'same',n if n!=t else None,sum(v in NAMES for v in M.values())
        break
    # one helper at a time
    loc=[m[3] for m in FN.finditer(t) if norm(m[2],m[4],m[5]) in KEY]; keepn=set(loc); best=None
    def tr(sk):
        q,_=convert(t,sk); a,x=asmi(q,INC)
        if a is None: q=addinc(q); a,x=asmi(q,INC)
        return q,a,x
    q,a,x=tr(keepn)
    if a!=w: return base,'FAIL '+str(x)[-200:],None,0
    best=q
    for h in loc:
        q,a,x=tr(keepn-{h})
        if a==w: keepn-={h}; best=q
    return base,'part '+','.join(sorted(keepn)),best if best!=t else None,len(loc)-len(keepn)
INC='/tmp/rlh-cleanup/inc'
if __name__=='__main__':
    shutil.rmtree(INC,True); shutil.copytree(ROOT+'/include',INC); s=open(INC+'/maths.h').read()
    m="/* The game's own inline vector helpers on VU0:"; assert m in s; s=s.replace(m,header()+m,1); open(INC+'/maths.h','w').write(s)
    fs=sorted(glob.glob(ROOT+'/src/*.c'))
    with ThreadPoolExecutor(22) as ex: R=list(ex.map(job,fs))
    print(collections.Counter(r[1].split()[0] for r in R),'helpers gone',sum(r[3] for r in R))
    for r in R:
        if r[1].split()[0] in('part','FAIL','BASE'): print(r[0],r[1][:140].replace('\n',' '))
    json.dump({r[0]:r[2] for r in R if r[2]},open('/tmp/rlh-cleanup/conv.json','w'))
