"""samecode.py COMMIT: do the headers since COMMIT leave the code of the files that don't match alone? Builds each src
file whose own text is unchanged since COMMIT and that isn't a match, in a worktree of COMMIT and here, the normal build,
and compares the assembly, without the lines that name files. A header change must not touch a replay-checked file's code: its check is of that code."""
import sys,os,re,subprocess,tempfile
from concurrent.futures import ThreadPoolExecutor
R=subprocess.run(['git','rev-parse','--show-toplevel'],capture_output=True,text=True).stdout.strip(); C=sys.argv[1]
T=tempfile.mkdtemp(prefix='samecode'); W=T+'/old'
subprocess.run(['git','worktree','add','-q','--detach',W,C],cwd=R,check=True)
try:
    tsv=[l.split('\t') for l in open(R+'/build/status.tsv')]
    names=[r[1] for r in tsv if len(r)>3 and r[3] not in('match','match-forced','inside') and os.path.exists(f'{R}/src/{r[1]}.c')]
    def code(root,n,tag):
        os.makedirs(f'{T}/{tag}',exist_ok=True); o=f'{T}/{tag}/{n}.o'; r=subprocess.run(['scripts/build.sh',f'src/{n}.c',o],cwd=root,capture_output=True,text=True)
        if r.returncode or not os.path.exists(o): return b'BROKEN '+(r.stderr or r.stdout).strip()[-120:].encode()
        s=b'\n'.join(l for l in open(o[:-2]+'.s','rb').read().splitlines() if b'.file' not in l and b'.build/' not in l and not l.startswith(b' #'))
        seen={}   # the labels by order of appearance: a new inline function in a header only shifts their numbers
        return re.sub(rb'\$L(\w*?)(\d+)',lambda m:b'$L'+m[1]+str(seen.setdefault(m[0],len(seen))).encode(),s)
    def go(n):
        a,b=f'{W}/src/{n}.c',f'{R}/src/{n}.c'
        if not os.path.exists(a) or open(a).read()!=open(b).read(): return n,'own text changed'
        x,y=code(W,n,'old'),code(R,n,'new')
        return n,y.decode() if y.startswith(b'BROKEN') else 'same' if x==y and x else 'DIFFERENT'
    with ThreadPoolExecutor(20) as p: out=list(p.map(go,names))
finally:
    subprocess.run(['git','worktree','remove','--force',W],cwd=R)
for k in ('same','own text changed'): print(k,sum(v==k for _,v in out))
for n,v in out:
    if v not in('same','own text changed'): print(n,v)
