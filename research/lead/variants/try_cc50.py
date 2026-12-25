"""cc50.py: the same statements in both arms of a second test of the value, at the start of each give-up block"""
from cc40 import *
V={}
I1,I2,I3='actor_start_idle(self);','creature->state = CREATURE_STATE_IDLE;','creature->target = 0;'
G1,G2=f'{FL} = 0;','creature->state = CREATURE_STATE_IDLE;'
def both(c,st,k,rev=0):
    """st: statements; the first k (or -k: the last) in both arms of if (c)"""
    if k==0: return ' '.join(st)
    if k>0: a,b=st[:k],st[k:]; return f'if ({c}) {{ {" ".join(a)} }} else {{ {" ".join(a)} }} '+' '.join(b)
    a,b=st[:k],st[k:]; return ' '.join(a)+f' if ({c}) {{ {" ".join(b)} }} else {{ {" ".join(b)} }}'
TC={'f':'flags','fg':'flags >= 0','fm':'flags & 0x1f','fl':'flags < 0','d1':f'{FL} & 1','d10':f'{FL} & 0x10'}
UC={'r':'r','r0':'r == 0','d10':f'{FL} & 0x10','d1':f'{FL} & 1','fl':'flags'}
FV={'flags':('flags = info->flags;','flags >= 0 || !(flags & 0x1f)'),'reuse':('flags = info->flags;','flags >= 0 || !(flags &= 0x1f)')}
RV={'plain':f'!({FL} & 0x10) || !(r = actor_follow_route_to_actor(self, target))','reuse':f'!(r = {FL} & 0x10) || !(r = actor_follow_route_to_actor(self, target))'}
for (tc,t1),kt,(uc,u1),ku,(fk,(fs,fc)),(rk,rc) in itertools.product(TC.items(),(0,1,2,3,-1,-2),UC.items(),(0,1,2,-1),FV.items(),RV.items()):
    if (kt==0 and tc!='f') or (ku==0 and uc!='r'): continue
    b=f'    {{ int r = 0;\n    {fs}\n    if ({fc}) {{ {both(t1,[I1,I2,I3],kt)} }} else if ({FL} & 1) {{ {MARK} }} else if ({rc}) {{ {both(u1,[G1,G2],ku)} }}\n    }}\n'
    if rk=='plain': b=b.replace('int r = 0;','int r;' if ku==0 or uc not in('r','r0') else 'int r = 0;')
    V[(n,f'{tc}{kt}{uc}{ku}{fk[0]}{rk[0]}')]=t[:k0]+b+t[j:]
if __name__=='__main__':
    print(len(V)); R=dsweep(V,10); open('w/cc50.c','w').write(V[R[0][0]])
