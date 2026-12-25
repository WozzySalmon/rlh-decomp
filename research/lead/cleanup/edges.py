sys=__import__('sys'); sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from tv import *
from tv import _D,_SN
import glob,collections
H=sorted(glob.glob(ROOT+'/include/*.h')); C=sorted(glob.glob(ROOT+'/src/*.c')); T={os.path.relpath(f,ROOT):open(f).read() for f in H+C}
nc=lambda t:re.sub(r'/\*.*?\*/',' ',t,flags=re.S)
# 1. several names at one address
A=collections.defaultdict(lambda:collections.defaultdict(set))
for f,t in T.items():
    for m in re.finditer(r'\b(\w+)\s*(?:\[[^\]]*\]\s*)*AT(?:_ABS)?\((0x[0-9a-f]+)\)',nc(t)): A[int(m[2],16)][m[1]].add(f)
    for m in re.finditer(r'OWN\((0x[0-9a-f]+),\s*([^;]*?)\)\s*;',nc(t),re.S):
        d=re.sub(r'\[[^\]]*\]|=.*','',m[2]); n=re.findall(r'\w+',d); A[int(m[1],16)][n[-1]].add(f)
D={a:n for a,n in A.items() if len(n)>1}; print('== addresses with several names:',len(D))
for a,n in sorted(D.items()): print(hex(a),{k:len(v) for k,v in n.items()})
# 2. same static inline body in several files
B=collections.defaultdict(list)
for f,t in T.items():
    for m in re.finditer(r'static __inline__ ([\w \*]+?)(\w+)\(([^)]*)\)\s*\{(.*?)\n\}',nc(t),re.S):
        par=re.findall(r'(\w+)\s*(?:,|$)',m[3]); b=m[4]
        for i,p in enumerate(par): b=re.sub(r'\b'+p+r'\b',f'P{i}',b)
        ty=re.sub(r'\w+\s*(,|$)',r'\1',m[3]); B[(m[1].strip(),re.sub(r'\s+','',ty),re.sub(r'\s+',' ',b).strip())].append((f,m[2]))
dup={k:v for k,v in B.items() if len({x[0] for x in v})>1}; print('== inline helpers written in several files:',len(dup),'copies',sum(len(v) for v in dup.values()))
for k,v in sorted(dup.items(),key=lambda kv:-len(kv[1]))[:30]: print(len(v),{x[1] for x in v},'|',k[2][:110],'|',[x[0][4:-2] for x in v][:6])
# 3. same struct in several files
S=collections.defaultdict(list)
for f,t in T.items():
    for m in re.finditer(r'typedef struct\s*(\w*)\s*\{([^{}]*)\}\s*(?:__attribute__\(\([^;]*\)\)\s*)?(\w+)\s*;',nc(t)): S[re.sub(r'\s+',' ',m[2]).strip()].append((f,m[3]))
ds={k:v for k,v in S.items() if len(v)>1}; print('== structures written several times:',len(ds))
for k,v in sorted(ds.items(),key=lambda kv:-len(kv[1]))[:25]: print(len(v),sorted({x[1] for x in v})[:6],'|',k[:100])
# 4. stale words in comments
forced=re.compile(r"forced match's\s*(?:\*\s*)?notes",re.S); F=[f for f,t in T.items() if forced.search(t)]; print('== "forced match\'s notes" in files not forced now:',len(F))
pins=[f for f,t in T.items() if f.startswith('src') and re.search(r'register pin|\bpinned\b|\bpins?\b',t) and not re.search(r'register[^;=]*asm\(',nc(t))]; print('== comments about pins, no pin:',len(pins)); print(F[:4],pins[:4])
