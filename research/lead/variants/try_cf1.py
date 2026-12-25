import sys; sys.argv=['x']
from argo import *
from be1 import hs
NS=ROOT+'/research/lead/nearstart/'
n='capture_copy_framebuffer'; t=open(NS+n+'.c').read(); O_=orig(n,305,(-99999,-99999)); 
nz=lambda z: re.sub(r'STR|(?<=,)0x3e$|(?<=v0,)6096$','#',z)
BX=[nz(N(z)) for z in O_]; BS=[nz(hs(z)) for z in O_]
TX='            quad.d[0] = (((tex >> 14) & 0x3f) << 16) | ((tex & 0x3fff) >> 5) | (((tex >> 20) & 0x3f) << 24);\n'; assert TX in t
A,B_,C='(((tex >> 14) & 0x3f) << 16)','((tex & 0x3fff) >> 5)','(((tex >> 20) & 0x3f) << 24)'
B2='((tex >> 5) & 0x1ff)'
TXF={}
for bn,b in (('b',B_),('b2',B2)):
    d={'A':A,'B':b,'C':C}
    for o in itertools.permutations('ABC'): TXF[bn+''.join(o)]='%s | %s | %s'%tuple(d[c] for c in o); TXF[bn+'('+''.join(o)+')']='%s | (%s | %s)'%tuple(d[c] for c in o)
i=t.index('        bits_x = 0;\n        bits_y = 0;\n'); j=t.index('        {\n            GsFrame *from = &target;',i); 
TG='''        if (draw_colour_flag & 1)
            target = *(GsFrame *)&draw_gs_state.tex_state_a;
        else
            target = *(GsFrame *)&draw_gs_state.tex_state_b;
'''; assert TG in t[i:j]
INL={'':'','i':'static __inline__ int bits_of(int size)\n{\n    int i = 1, bits = 0;\n\n    while (i < size) {\n        i <<= 1;\n        bits++;\n    }\n    return bits;\n}\n','f':'static __inline__ int bits_of(int size)\n{\n    int i, bits = 0;\n\n    for (i = 1; i < size; i <<= 1)\n        bits++;\n    return bits;\n}\n','f2':'static __inline__ int bits_of(int size)\n{\n    int i, bits;\n\n    for (i = 1, bits = 0; i < size; i <<= 1, bits++)\n        ;\n    return bits;\n}\n'}
def lp(k,v,e):
    return {'w':f'        i = 1;\n        while (i < {e}) {{\n            i <<= 1;\n            {v}++;\n        }}\n','f':f'        for (i = 1; i < {e}; i <<= 1)\n            {v}++;\n','f2':f'        for (i = 1; i < {e}; i <<= 1, {v}++)\n            ;\n','sh':f'        while ((1 << {v}) < {e})\n            {v}++;\n','w2':f'        i = 1;\n        while (i < {e}) {{\n            {v}++;\n            i <<= 1;\n        }}\n'}[k]
I0={'xy':'        bits_x = 0;\n        bits_y = 0;\n','yx':'        bits_y = 0;\n        bits_x = 0;\n'}
PRE={}
for o in ('0T','T0'):
    for z in I0:
        for l1 in ('w','f','f2','w2'):
            PRE[(o,z,l1)]=(('' if o=='T0' else I0[z])+TG+(I0[z] if o=='T0' else '')+lp(l1,'bits_x','frame->width')+lp(l1,'bits_y','frame->height'),'')
for l1 in ('w','f','f2'):
    PRE[('each',l1)]=(TG+'        bits_x = 0;\n'+lp(l1,'bits_x','frame->width')+'        bits_y = 0;\n'+lp(l1,'bits_y','frame->height'),'')
    PRE[('each T last',l1)]=('        bits_x = 0;\n'+lp(l1,'bits_x','frame->width')+'        bits_y = 0;\n'+lp(l1,'bits_y','frame->height')+TG,'')
for q in ('i','f','f2'):
    PRE[('inl',q)]=(TG+'        bits_x = bits_of(frame->width);\n        bits_y = bits_of(frame->height);\n',INL[q]); PRE[('inl first',q)]=('        bits_x = bits_of(frame->width);\n        bits_y = bits_of(frame->height);\n'+TG,INL[q])
k=t.index('void capture_copy_framebuffer(')
def mk(tx,p,cx=0):
    b,h=PRE[p]; x=t[:k]+h+t[k:i]+b+t[j:]; x=x.replace(TX,'            quad.d[0] = '+TXF[tx]+';\n')
    return as_cxx(x) if cx else x
def two(kv):
    try: q=ours(kv[1],n)[0]; return dist([nz(hs(z)) for z in q],BS),dist([nz(N(z)) for z in q],BX),len(q),kv[0]
    except BaseException as e: return 9999,9999,0,kv[0],str(e)[-120:]
def run(V,top=12):
    two(next(iter(V.items())))
    with ThreadPoolExecutor(22) as ex: R=sorted(ex.map(two,V.items()),key=lambda r:(r[1],r[0]))
    print(len(V)); [print(r) for r in R[:top]]; return R
if __name__=='__main__':
    print(two(('now',t)))
    V={(tx,p):mk(tx,p) for tx in TXF for p in PRE}; R=run(V); print(min(r[:4] for r in R)); print([r for r in R if r[0]==9999][:2])
