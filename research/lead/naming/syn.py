"""syn.py ROOT: compile every file of a checkout, syntax only; prints each error once, grouped"""
import sys,re,glob,os,subprocess,tempfile,collections
from concurrent.futures import ThreadPoolExecutor
ROOT=sys.argv[1].rstrip('/')+'/'; R='/root/projects/rlh/rlh-decomp/'; D=R+'compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111/cpp'; SN=R+'compilers/ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111'
W=tempfile.mkdtemp()
def one(f):
    n=os.path.basename(f)[:-2]; t=open(f).read(); cxx=re.search(r'^#define BUILT_AS_CXX\b',t,re.M); b=f'{W}/{n}'
    r=subprocess.run([D,'-lang-c','-I'+ROOT+'include','-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',f,'-o',b+'.i'],capture_output=True,text=True)
    u=b+'.i'; ex=[]
    if cxx: i=open(u).read(); u=b+'.cc'; open(u,'w').write('extern "C" {\n'+i+'\n}\n'); ex=['-fno-exceptions','-fno-rtti']
    p=subprocess.run([R+'compilers/wibo',SN+('/cc1plus.exe' if cxx else '/cc1.exe'),os.path.basename(u),'-O0','-G8','-quiet','-Werror-implicit-function-declaration']+ex+['-o',n+'.s'],cwd=W,capture_output=True,text=True,errors='replace')
    if p.returncode not in(0,33): print('CRASH',f,p.returncode)
    for x in ('.i','.cc'):
        try: os.remove(b+x)
        except OSError: pass
    return [l.replace(ROOT,'') for l in (r.stderr+p.stderr+p.stdout).split('\n') if re.match(r'.*?:\d+: ',l) and 'warning' not in l], p.returncode, f
E=collections.Counter(); bad=0
with ThreadPoolExecutor(22) as ex:
    for e,rc,f in ex.map(one,sorted(glob.glob(ROOT+'src/*.c'))):
        bad+=bool(e)
        for l in e: E[l]+=1
print(bad,'files with errors,',len(E),'distinct')
for l,c in sorted(E.items())[:int(sys.argv[2]) if len(sys.argv)>2 else 80]: print(c,l[:190])
