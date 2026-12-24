"""reglen.py: lens(V, pattern): the compiler's own counts (uses, instructions lived over) of the variables whose lreg line matches"""
import subprocess
from tryv import *
def rl(n,tag,t,pat):
    d=f'{S}/{n}/{tag}'; os.makedirs(d,exist_ok=True); open(f'{d}/{n}.c','w').write(t)
    subprocess.run([sys.executable,'gdump.py',f'{n}:{tag}','l'],capture_output=True)
    g=f'dumps/{n}.{tag}'; f=[x for x in os.listdir(g) if x.endswith('.lreg')][0]; s=open(f'{g}/{f}').read(); s=s[:s.index('\n(note') if '\n(note' in s else None]
    return tag,[re.sub(r'; (GR|FP).*','',l)[9:90] for l in s.split('\n') if l.startswith('Register') and re.search(pat,l)]
def lens(V,pat):
    with ThreadPoolExecutor(12) as ex: return list(ex.map(lambda kv:rl(kv[0][0],kv[0][1],kv[1],pat),V.items()))
