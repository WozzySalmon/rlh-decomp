"""cuid.py: cuids(dict tag->text, name): instruction count at gcse for each variant (the hash table's size is half of it)"""
import subprocess
from tryv import *
from concurrent.futures import ThreadPoolExecutor
def cu(n,tag,t):
    one_dir=f'{S}/{n}/{tag}'; os.makedirs(one_dir,exist_ok=True); open(f'{one_dir}/{n}.c','w').write(t)
    subprocess.run([sys.executable,'gdump.py',f'{n}:{tag}','G'],capture_output=True)
    r=subprocess.run([sys.executable,'hs.py',f'{n}.{tag}'],capture_output=True,text=True).stdout
    m=re.search(r"\$1 = (\d+)', '\$2 = (\d+)",r); return tag,m and (int(m[1]),int(m[2]))
def cuids(V):
    with ThreadPoolExecutor(12) as ex: return list(ex.map(lambda kv:cu(kv[0][0],kv[0][1],kv[1]),V.items()))
