"""tn.py: table size T and pseudo numbers for a text: gcse's own view, quick (stops after the dump)"""
import subprocess,os,re,threading
R='/root/projects/rlh/rlh-decomp'; DD=R+'/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111'
def gt(text,rx,inc=None):
    d=f'tn/{os.getpid()}_{threading.get_ident()}'; os.makedirs(d,exist_ok=True); open(d+'/x.c','w').write(text)
    cx='#define BUILT_AS_CXX' in text
    subprocess.run([DD+'/cpp','-lang-c']+([f'-I{inc}'] if inc else [])+['-I'+R+'/include','-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',d+'/x.c','-o',d+'/x.i'],capture_output=True)
    f='x.i'
    if cx: open(d+'/x.cc','w').write('extern "C" {\n'+open(d+'/x.i').read()+'}\n'); f='x.cc'
    try: os.remove(d+'/x.gcse')
    except OSError: pass
    subprocess.run([DD+('/cc1plus' if cx else '/cc1'),f,'-O2','-G8','-quiet']+(['-fno-exceptions','-fno-rtti'] if cx else [])+['-dG','-dumpbase','x','-o','x.s'],cwd=d,capture_output=True)
    try: t=open(d+'/x.gcse').read()
    except OSError: return None
    out=[]
    for part in t.split(';; Function')[1:] or [t]:
        if 'Expression hash table' not in part: continue
        i=part.index('Expression hash table'); T=int(re.search(r'\((\d+) buckets',part[i:])[1])
        rows=[(int(a),int(h),re.sub(r'\s+',' ',s)) for a,h,s in re.findall(r'Index (\d+) \(hash value (\d+)\)\n\s*(.*?)(?=\nIndex|\n\n)',part[i:],re.S)]
        out.append((T,[r for r in rows if re.search(rx,r[2])]))
    return out[-1] if out else None
