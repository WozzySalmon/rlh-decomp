"""dis.py NAME: the original's instructions, calls by name, float constants decoded, slots compact."""
import json,re,subprocess,sys,struct
from tryv import ROOT
J=json.load(open('/root/projects/rlh/run_like_hell_bevy/local-reference/ghidra-symbols.json'))
def items(x): return x.items() if isinstance(x,dict) else ((None,v) for v in x)
F={}
fs=J['functions']
for k,v in items(fs):
    if isinstance(v,dict):
        a=v.get('address') or v.get('addr') or v.get('start') or k; n=v.get('name') or k
    elif isinstance(v,(list,tuple)): a,n=(v[0],v[1]); 
    else: a,n=k,v
    try: a=int(str(a),16) if not isinstance(a,int) else a
    except ValueError: a,n=int(str(n),16),a
    F[a]=n
B={n:a for a,n in F.items()}
def main(n):
    s=open(f'{ROOT}/src/{n}.c').read(); m=re.search(r'%s\s+(?:\*\s+)?0x([0-9a-fA-F]+)'%n,s[:400]); a=B.get(n) or int(m[1],16)
    e=min(x for x in F if x>a) if any(x>a for x in F) else a+0x4000
    o=subprocess.run(['/root/tools/rlh-dis.sh','%x'%a,'%x'%e],capture_output=True,text=True).stdout
    L=[]
    for l in o.split('\n'):
        p=l.split('\t')
        if len(p)<3: continue
        L.append((int(p[0].strip(' :'),16),p[2].strip(),p[3].strip() if len(p)>3 else ''))
    tg={int(re.search(r'0x([0-9a-f]+)$',x[2])[1],16) for x in L if x[1].startswith('b') and re.search(r'0x([0-9a-f]+)$',x[2])}
    at=None; hi=None
    for ad,op,ar in L:
        if ad in tg: print('L%x:'%(ad-a))
        c=''
        m=re.search(r'0x([0-9a-f]+)$',ar)
        if op in('jal','j') and m: ar=F.get(int(m[1],16),'?'+m[1])
        elif op.startswith('b') and m: ar=re.sub(r'0x[0-9a-f]+$','L%x'%(int(m[1],16)-a),ar)
        if op=='lui': r,v=ar.split(','); hi={**(hi or {}),r:int(v,16)<<16}
        elif op=='ori' and hi and ar.split(',')[1] in hi: r,q,v=ar.split(','); hi[r]=hi[q]|int(v,16)
        elif op=='mtc1' and hi and ar.split(',')[0]=='at': c=' ; %g'%struct.unpack('f',struct.pack('I',hi['at']))[0]
        elif hi and re.search(r'(-?\d+)\((\w+)\)$',ar):
            q=re.search(r'(-?\d+)\((\w+)\)$',ar)
            if q[2] in hi and q[2]!='sp': c=' ; %x'%(hi[q[2]]+int(q[1]))
        elif op=='addiu' and hi and ar.split(',')[1] in hi: c=' ; %x'%(hi[ar.split(',')[1]]+int(ar.split(',')[2]))
        print('%4x %s %s%s'%(ad-a,op,ar,c))
main(sys.argv[1])
