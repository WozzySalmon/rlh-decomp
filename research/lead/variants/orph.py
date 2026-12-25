"""orph.py [NAME]: strings in the game's data that nothing points at, each with the functions whose strings sit just before and after"""
import re,struct,json,sys,bisect
E="/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)/SLUS_200.37"; B=open(E,'rb').read()
shoff,=struct.unpack_from('<I',B,0x20); n,=struct.unpack_from('<H',B,0x30); si,=struct.unpack_from('<H',B,0x32)
S=[struct.unpack_from('<10I',B,shoff+40*i) for i in range(n)]
nm=lambda o:B[S[si][4]+o:B.index(b'\0',S[si][4]+o)].decode()
sec={nm(s[0]):s for s in S}
def data(name): s=sec[name]; return s[3],B[s[4]:s[4]+s[5]]
ta,tx=data('.text'); W=struct.unpack('<%dI'%(len(tx)//4),tx)
gp=0x416f70 if False else None
sym=json.load(open('/root/projects/rlh/run_like_hell_bevy/local-reference/ghidra-symbols.json'))
fn=sorted(tuple(x) for x in json.load(open('/root/projects/rlh/run_like_hell_bevy/local-reference/ghidra-symbols.json'))['functions'])
FA=[f[0] for f in fn]
GP=int(sys.argv[1],16) if len(sys.argv)>1 else 0x417370
refs={}
hi={}
cur=None
for i,w in enumerate(W):
    a=ta+4*i
    k=bisect.bisect_right(FA,a)-1
    if k!=cur: cur=k; hi={28:GP}
    op=w>>26; rs=w>>21&31; rt=w>>16&31; im=w&0xffff; s=im-0x10000 if im&0x8000 else im
    if op==15: hi[rt]=im<<16
    elif op in(9,0x20,0x21,0x22,0x23,0x24,0x25,0x27,0x28,0x29,0x2b,0x31,0x39,0x37,0x3f,0x1e,0x1f,0x36,0x3e,0x1a,0x1b) and rs in hi:
        refs.setdefault((hi[rs]+s)&0xffffffff,set()).add(fn[k][1])
    elif op==13 and rs in hi: refs.setdefault(hi[rs]|im,set()).add(fn[k][1])
D=set()
for name in ('.data','.rodata','.sdata','.vudata'):
    a,b=data(name)
    for i in range(0,len(b)-3,4): D.add(struct.unpack_from('<I',b,i)[0])
OUT=[]
for name in ('.rodata','.sdata','.data'):
    a,b=data(name); 
    for m in re.finditer(rb'(?:(?<=\0)|^)[\t\n\r\x20-\x7e]{4,}\0',b):
        p=a+m.start()
        if p%8 and name!='.data': continue
        OUT.append((p,name,m[0][:-1].decode(),refs.get(p),p in D))
if __name__=='__main__':
    ro=[o for o in OUT if o[1]=='.rodata']; print(len(ro),'strings in .rodata, orphans:',sum(1 for o in ro if not o[3] and not o[4]))
    for i,o in enumerate(ro):
        if not o[3] and not o[4]:
            pr=next((x for x in ro[i-1::-1] if x[3]),None) if i else None; nx=next((x for x in ro[i+1:] if x[3]),None)
            print('%x'%o[0],repr(o[2][:70]),'| before:',sorted(pr[3])[:2] if pr else '','| after:',sorted(nx[3])[:2] if nx else '')
