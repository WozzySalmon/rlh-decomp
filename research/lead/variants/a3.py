import sys,subprocess
from op import *
def arm3(path,name='fx_mat_bridge'):
    f=open(path).read(); v,a,b=seqs((name,'r'),f); print(v[:60])
    i=next(i for i,q in enumerate(a) if q.startswith('andi v0') and q.endswith(',0x1')); j=next(j for j in range(i,len(a)) if a[j].startswith('lbu'))
    L=[q for q in a[i:j] if not q.startswith(('lui at','sll zero'))]; print(' ; '.join(L))
    subprocess.run(['./rtl.sh',path,'/tmp/rtl','-dg'],capture_output=True)
    g=open('/tmp/rtl/'+path.split('/')[-1][:-2]+'.greg').read(); print(re.findall(r'Register \d+ now.*',g),[re.findall(r'reg (\d+)',x) for x in re.split(r'Spilling for insn',g)[1:] if 'reg ' in x[:60]])
if __name__=='__main__':
    for p in sys.argv[1:]: arm3(p)
