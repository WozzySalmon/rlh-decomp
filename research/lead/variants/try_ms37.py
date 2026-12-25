from ms30 import *
import sys
V={}
s0=t.index('        int left = x >= 0 ? x : 0;'); s1=t.index('        QUADS[0].d[0] = 0x1000000000000005UL;')
LO={'tern':'{v} = {e} >= 0 ? {e} : 0;','ifz':'{v} = 0; if ({e} >= 0) {v} = {e};','ifl':'{v} = {e}; if ({v} < 0) {v} = 0;','ifl2':'{v} = {e}; if ({e} < 0) {v} = 0;','else':'if ({e} >= 0) {v} = {e}; else {v} = 0;','max':'{v} = MAX({e}, 0);','max0':'{v} = MAX(0, {e});','lt':'{v} = (long){e} >= 0 ? (long){e} : 0;'}
HI={'min':'{v} = MIN({a} - 1, {b});','if':'{v} = {b}; if ({a} - 1 < {v}) {v} = {a} - 1;'}
def terms(cast,vs):
    y1,x1,y0,x0=vs
    return {'Y1':f'(({cast}){y1} << 48)','X0':f'({cast}){x0}' if cast else x0,'Y0':f'(({cast}){y0} << 32)','X1':f'(({cast}){x1} << 16)'}
orders=[(a,b,c,d) for (a,b) in (('X0','Y1'),('Y1','X0')) for (c,d) in (('Y0','X1'),('X1','Y0'))]; orders+= [(c,d,a,b) for a,b,c,d in orders]
src0='QUADS[1].d[0] = scissor(bottom, right, top, left);'
pre='#ifndef MAX\n#define MAX(a, b) ((a) > (b) ? (a) : (b))\n#endif\n'
for (l1k,l1),(hk,h),(t1,t2),o,cast,how in itertools.product(LO.items(),HI.items(),itertools.product(('int','long','unsigned int'),('int','long')),orders,('long','unsigned long'),('m','fl','fi','fu','fs')):
    ds=l1.format(v='left',e='x')+' '+h.format(v='right',a='movie_subtitle_screen_width',b='x + box_width')+' '+l1.format(v='top',e='y')+' '+h.format(v='bottom',a='movie_subtitle_screen_height',b='y + box_height')
    dec=f'        {t1} left, top; {t2} right, bottom;\n'
    T_=terms(cast,('bottom','right','top','left') if how=='m' else ('y1','x1','y0','x0'))
    a,b,c,d=[T_[q] for q in o]; e=f'({a} | {b}) | ({c} | {d})'
    if how=='m': x=t[:s0]+dec+'        '+ds+'\n'+t[s1:].replace(src0,f'QUADS[1].d[0] = {e};',1)
    else:
        pt={'fl':'long','fi':'int','fu':'unsigned long','fs':'unsigned int'}[how]
        x=t[:i0].replace('long y1, long x1, long y0, long x0',', '.join(f'{pt} {q}' for q in ('y1','x1','y0','x0')))+f'    return {e};\n'+t[i1:s0]+dec+'        '+ds+'\n'+t[s1:]
    V[(n,f'{l1k}{hk}{t1[0]}{t2[0]}{"".join(o)}{cast[0]}{how}')]=x.replace('static __inline__ unsigned long scissor',pre+'static __inline__ unsigned long scissor',1)
if __name__=='__main__':
    ks=list(V); print(len(ks)); R=dsweep(V,12); open('w/ms37.c','w').write(V[R[0][0]])
