"""ghost2.py: insns alive in the last dump (dbr) that print no line, over all of src: by pattern name"""
import os,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
from collections import Counter
R='/root/projects/rlh/rlh-decomp/src/'
def scan(path,d):
    subprocess.run(['./dmp.sh',path,d,'-dp'],capture_output=True)
    e='a.cc' if os.path.exists(d+'/a.cc.dbr') else 'a.i'
    out=[]
    try: t=open(f'{d}/{e}.dbr').read(); s=open(f'{d}/a.s').read()
    except OSError: return None
    # per function: uids restart
    F=re.split(r'\n;; Function ([^\n]*)\n',t); pr=Counter(re.findall(r'#\s+(\d+)\s+(\S+?)(?:/\d+)?\s+\[length',s))
    P=Counter()
    for (u,nm),c in pr.items(): P[(u,nm.split('/')[0])]+=c
    for i in range(1,len(F),2):
        for m in re.finditer(r"\((insn)(?:/[\w:]+)*(?::TI)? (\d+) -?\d+ -?\d+ ((?:(?!\n\n).)*?)\} ",F[i+1],re.S):
            b=' '.join(m.group(3).split()); k=re.search(r'\{(\S+)$',b)
            if not k: continue
            nm=k.group(1)
            if P[(m.group(2),nm)]>0: P[(m.group(2),nm)]-=1; continue
            out.append((F[i][:60],nm,b[:170]))
    return out
if __name__=='__main__':
    fs=sorted(f for f in os.listdir(R) if f.endswith('.c')); a,b=int(sys.argv[1]),int(sys.argv[2])
    def one(f):
        d=f'w/gh/{f[:-2]}'; o=scan(R+f,d); subprocess.run(['rm','-rf',d]); return f,o
    C=Counter(); ex={}
    with ThreadPoolExecutor(22) as p:
        for f,o in p.map(one,fs[a:b]):
            for fn,nm,s in o or []: C[nm]+=1; ex.setdefault(nm,[]).append((fn,s))
    for nm,c in C.most_common(40): print(c,nm,len({e[0] for e in ex[nm]}),ex[nm][0],[e[0] for e in ex[nm][1:6]])
