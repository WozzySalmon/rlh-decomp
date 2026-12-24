from enumtest import *
import sys
def ed(names):
    def f(d):
        p=d+'/maths.h'; t=open(p).read()
        if 'd' in names: t=t.replace('"r"(PA), "r"(PB) : "memory")','"r"(PA), "r"(PB))').replace('"r"(PA), "r"(PB) : "$2", "memory")','"r"(PA), "r"(PB) : "$2")')
        if 'n' in names: t=t.replace(': : "r"(PA) : "memory")',': : "r"(PA))')
        if 'l' in names: t=t.replace(': "=f"(r) : "r"(p) : "memory");',': "=f"(r) : "r"(p));')
        open(p,'w').write(t)
    return f
USE=[os.path.basename(p)[:-2] for p in glob.glob(ROOT+'/src/*.c') if re.search(r'VU0_|vec3_\w+_inline|vu0_|_t8|unit',open(p).read())]
M=set(files('match')); 
fm=[n for n in USE if n in M]; fu=[n for n in USE if n not in M]
print(len(fm),len(fu))
for k in sys.argv[1:]:
    r=trial('mem_'+k,ed(k),fm); print(k,'broken:',[(n,v[:40]) for n,v in r if not v.startswith('MATCH')])
