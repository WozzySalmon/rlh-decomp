"""uses.py FIELDS.json OUT.json ROOT: exact uses of the fields left.py lists ({file, struct, field}), by hiding each and reading the
compiler's "no member named" errors. OUT: {file|struct|field: [[file, line, text]]}. ROOT an absolute path"""
import re,os,glob,json,subprocess,sys,shutil,collections
from concurrent.futures import ThreadPoolExecutor
R='/root/projects/rlh/rlh-decomp/'; D=R+'compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111/cpp'; SN=R+'compilers/ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111'
F=json.load(open(sys.argv[1]))
W=__import__('tempfile').mkdtemp()
S=sys.argv[3].rstrip('/')+'/'
src=sorted(glob.glob(S+'src/*.c')); txt={f:open(f).read() for f in src+glob.glob(S+'include/*.h')}
inc={os.path.basename(f):set(re.findall(r'#include "(\w+\.h)"',txt[f])) for f in txt}
MEM={}
def members(f):
    if f not in MEM: MEM[f]=set(re.findall(r'(?:\.|->)\s*(\w+)',re.sub(r'/\*.*?\*/','',txt[f],flags=re.S)))
    return MEM[f]
def closure(h):
    s={h}; ch=True
    while ch:
        ch=False
        for k,v in inc.items():
            if k.endswith('.h') and k not in s and v&s: s.add(k); ch=True
    return s
def compile_(f,I,work):
    n=os.path.basename(f)[:-2]; base=f'{work}/{n}'
    r=subprocess.run([D,'-lang-c']+[f'-I{i}' for i in I]+['-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',f,'-o',base+'.i'],capture_output=True,text=True)
    cxx=re.search(r'^#define BUILT_AS_CXX\b',open(f).read(),re.M); u=base+'.i'; ex=[]
    if cxx: i=open(u).read(); u=base+'.cc'; open(u,'w').write('extern "C" {\n'+i+'\n}\n'); ex=['-fno-exceptions','-fno-rtti']
    p=subprocess.run([R+'compilers/wibo',SN+('/cc1plus.exe' if cxx else '/cc1.exe'),os.path.basename(u),'-O0','-G8','-quiet']+ex+['-o',n+'.s'],cwd=work,capture_output=True,text=True,errors='replace')
    if p.returncode not in(0,33): print('CRASH',f,p.returncode,p.stderr[-120:])
    out=[]
    for l in (p.stderr+p.stdout).split('\n'):
        m=re.match(r"(.*?):(\d+): .*?no member named `(\w+)'",l)
        if m: out.append((m.group(1),int(m.group(2)),m.group(3)))
    for x in ('.i','.cc','.s'):
        try: os.remove(base+x)
        except OSError: pass
    return out
def hide(t,struct,names):
    """the struct's text with the fields renamed"""
    for m in re.finditer(r'(struct|union)\s*(\w+)?\s*\{',t):
        d=0;i=m.end()-1
        while True:
            if t.startswith('/*',i): i=t.index('*/',i)+2; continue
            if t[i]=='{': d+=1
            if t[i]=='}':
                d-=1
                if d==0: break
            i+=1
        tail=re.match(r'\s*(?:__attribute__\(\([^;]*\)\)\s*)?(\w+)?',t[i+1:]); nm=(tail and tail.group(1)) or m.group(2) or '?'
        if nm in('AT','AT_ABS'): nm=m.group(2) or '?'
        if nm!=struct: continue
        b=t[m.end():i]
        for n in names: b=re.sub(r'\b'+n+r'\b(?=(?:\[[^\]]*\])*\s*(?::\s*\d+)?;)','ZZ_'+n,b)
        return t[:m.end()]+b+t[i:]
if __name__=='__main__':
    G=collections.defaultdict(list)
    for o in F: G[(o['file'],o['struct'])].append(o['field'])
    def job(kv):
        (f,s),names=kv; res=collections.defaultdict(set); base=os.path.basename(f); w=f'{W}/{base}_{s}'; shutil.rmtree(w,True); os.makedirs(w+'/inc')
        t=hide(txt[S+f],s,set(names))
        if t is None: return (f,s),{}
        if f.startswith('include'):
            [os.symlink(h,f'{w}/inc/{os.path.basename(h)}') for h in glob.glob(S+'include/*.h') if os.path.basename(h)!=base]; open(f'{w}/inc/{base}','w').write(t); cl=closure(base); fs=[x for x in src if inc[os.path.basename(x)]&cl]; N=set(names); hu=any(members(S+'include/'+h)&N for h in inc if h.endswith('.h')); fs=([x for x in fs if members(x)&N]+([fs[0]] if hu and fs else []))
            for x in fs:
                for a,l,n in compile_(x,[w+'/inc'],w): res[n].add((a.replace(S,'').replace(w+'/inc/','include/'),l))
        else:
            p=f'{w}/{base}'; open(p,'w').write(t)
            for a,l,n in compile_(p,[S+'include'],w): res[n].add((a.replace(w+'/','src/').replace(S,''),l))
        shutil.rmtree(w,True); return (f,s),{k:sorted(v) for k,v in res.items()}
    U={}
    with ThreadPoolExecutor(22) as ex:
        for (f,s),r in ex.map(job,G.items()):
            for n in G[(f,s)]: U[f'{f}|{s}|{n}']=[[a,l,(txt.get(S+a,'').split('\n')+['']*(l+1))[l-1].strip()[:150]] for a,l in r.get(n,[])]
    json.dump(U,open(sys.argv[2],'w'),indent=0)
    print(len(U),sum(map(len,U.values())))
