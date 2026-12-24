"""loopn.py: loopn({tag: text}): per variant, the loop pass's 'real insns' lines and where constant reg moves went"""
import subprocess,os,re
from concurrent.futures import ThreadPoolExecutor
def loopn(V,pat='-1'):
    def go(kv):
        k,t=kv; d=f'ln/{k}'; os.makedirs(d,exist_ok=True); open(f'{d}/f.c','w').write(t)
        subprocess.run(['./rtl.sh',f'{d}/f.c',d,'-dL'],capture_output=True)
        s=open(f'{d}/f.loop').read()
        return k,re.findall(r'(\d+) real insns',s),re.findall(r'Insn (\d+): regno (\d+) \(life (\d+)\), (?:move-insn )?(?:savings (\d+) )? *(not desirable|moved to|done.*)',s)
    with ThreadPoolExecutor(20) as p: return list(p.map(go,V.items()))
