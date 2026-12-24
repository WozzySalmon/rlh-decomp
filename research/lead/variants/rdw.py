"""rdw.py ADDR COUNT [BASE]: words of the original at an address (jump tables: minus BASE)"""
import struct,glob,sys
R='/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)'
f=[p for p in glob.glob(R+'/**/*',recursive=True) if 'SLUS' in p.upper()][0]
d=open(f,'rb').read(); ph=struct.unpack_from('<I',d,28)[0]; n=struct.unpack_from('<H',d,44)[0]
a=int(sys.argv[1],16); k=int(sys.argv[2],0); b=int(sys.argv[3],16) if len(sys.argv)>3 else 0
for i in range(n):
    t,o,v,p,fs=struct.unpack_from('<5I',d,ph+32*i)
    if t==1 and v<=a<v+fs: print(' '.join('%d:%x'%(j,x-b) for j,x in enumerate(struct.unpack_from('<%dI'%k,d,o+a-v))))
