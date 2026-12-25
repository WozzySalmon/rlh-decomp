"""layout.py ROOT OUT.json: the size of every struct in the headers, by compiling a probe: compare before and after a rename"""
import re,glob,os,subprocess,sys,json,tempfile
from concurrent.futures import ThreadPoolExecutor
ROOT=sys.argv[1].rstrip('/')+'/'; R='/root/projects/rlh/rlh-decomp/'; D=R+'compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111/cpp'; SN=R+'compilers/ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111'; W=tempfile.mkdtemp()
def structs(t):
    for m in re.finditer(r'typedef\s+(?:struct|union)\s*(\w+)?\s*\{',t):
        d=0;i=m.end()-1
        while True:
            if t.startswith('/*',i): i=t.index('*/',i)+2; continue
            if t[i]=='{': d+=1
            if t[i]=='}':
                d-=1
                if d==0: break
            i+=1
        tail=re.match(r'\s*(?:__attribute__\(\([^;]*\)\)\s*)?(\w+)\s*;',re.sub(r'__attribute__\(\((?:[^()]|\([^()]*\))*\)\)','',t[i+1:i+200]))
        if tail: yield tail.group(1)
def one(h):
    t=open(h).read(); n=os.path.basename(h)[:-2]; S=sorted(set(structs(t))); b=f'{W}/{n}'
    open(b+'.c','w').write(f'#include "{n}.h"\n'+''.join(f'const int SZ_{s}=sizeof({s});\n' for s in S))
    subprocess.run([D,'-lang-c','-I'+ROOT+'include','-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',b+'.c','-o',b+'.i'],capture_output=True)
    p=subprocess.run([R+'compilers/wibo',SN+'/cc1.exe',n+'.i','-O0','-G0','-quiet','-o',n+'.s'],cwd=W,capture_output=True,text=True,errors='replace')
    try: s=open(b+'.s').read()
    except OSError: return {n+'!':p.stderr[-200:]}
    return {f'{n}.h|{a}':int(v,0) for a,v in re.findall(r'SZ_(\w+):\s*\n\s*\.word\s+(\S+)',s)}
out={}
with ThreadPoolExecutor(20) as ex:
    for r in ex.map(one,sorted(glob.glob(ROOT+'include/*.h'))): out.update(r)
json.dump(out,open(sys.argv[2],'w')); print(len(out),[ (k,v[:120]) for k,v in out.items() if k.endswith('!')][:5])
