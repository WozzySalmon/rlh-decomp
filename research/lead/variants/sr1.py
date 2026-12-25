import struct,re
d=open('/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)/SLUS_200.37','rb').read(); ph=struct.unpack('<I',d[28:32])[0]
def rd(a,n):
    for i in range(struct.unpack('<H',d[44:46])[0]):
        t,o,v,pa,fs,ms,fl,al=struct.unpack('<8I',d[ph+32*i:ph+32*i+32])
        if v<=a<v+fs: return d[o+a-v:o+a-v+n]
T=struct.unpack('<103I',rd(0x400000-19840,412)); F=0x1c8ab8
from collections import defaultdict
g=defaultdict(list)
for i,a in enumerate(T): g[a-F].append(i)
O=sorted(g.items())
s=open('/root/projects/rlh/rlh-decomp/src/script_run_actions.c').read()
src=[int(x,0) for x in re.findall(r'^\s*case (\w+):',s,re.M)]
if __name__=='__main__':
    print(len(O),'bodies'); print('orig order:',[ (hex(a),c) for a,c in O])
    print('ours source order:',src[:120])
