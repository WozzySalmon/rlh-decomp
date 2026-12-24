"""slotv.py: stack offsets each variant stores to, in order, from START to END of the function (hex)"""
import re,sys,subprocess
def offs(name,tag,lo,hi):
    o=subprocess.run([sys.executable,'sd.py',f'{name}:{tag}','%x'%lo,'%x'%hi],capture_output=True,text=True).stdout; a=[];b=[]
    for l in o.split('\n'):
        m=re.search(r'ours (.*?)\s+target (.*)',l)
        if not m: continue
        for s,x in ((m[1],a),(m[2],b)):
            q=re.match(r's[dw]c?1? .*,(\d+)\(sp\)',s)
            if q: x.append(int(q[1]))
    return a,b
if __name__=='__main__':
    n,t=sys.argv[1].split(':'); a,b=offs(n,t,int(sys.argv[2],16),int(sys.argv[3],16)); print(t,'ours  ',a); print(t,'target',b)
