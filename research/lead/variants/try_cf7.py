import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): from cf6 import *
MM={}
def body(m): return m
B={'P0':'do { *((u128 *)dma_cursor)++ = (*(u128 *)(from)); } while (0)','cast':'do { *(*(u128 **)&dma_cursor)++ = *(u128 *)(from); } while (0)','void':'do { *(*(void **)&dma_cursor ? (u128 *)dma_cursor : (u128 *)dma_cursor) = 0; } while (0)',
'loc p':'do { u128 *p_ = (u128 *)dma_cursor; *p_ = *(u128 *)(from); dma_cursor = (void *)(p_ + 1); } while (0)',
'loc cast':'do { u128 *p_ = *(u128 **)&dma_cursor; *p_ = *(u128 *)(from); *(u128 **)&dma_cursor = p_ + 1; } while (0)',
'loc cast2':'do { u128 *p_ = *(u128 **)&dma_cursor; *p_ = *(u128 *)(from); dma_cursor = (void *)(p_ + 1); } while (0)',
'loc cast3':'do { u128 *p_ = (u128 *)dma_cursor; *p_ = *(u128 *)(from); *(u128 **)&dma_cursor = p_ + 1; } while (0)',
'uint':'do { *(*(unsigned int *)&dma_cursor ? *(u128 **)&dma_cursor : 0) = 0; } while (0)',
'int':'do { *(u128 *)*(int *)&dma_cursor = *(u128 *)(from); *(int *)&dma_cursor += 16; } while (0)',
'char':'do { *((u128 *)*(char **)&dma_cursor) = *(u128 *)(from); *(char **)&dma_cursor += 16; } while (0)',
'P0n':'{ *((u128 *)dma_cursor)++ = (*(u128 *)(from)); }'}
del B['void'],B['uint']
W={}
cut=t.index('        bits_x = 0;\n        bits_y = 0;\n')
def build(tx,a,b,mode,p):
    x=mk(tx,p); c=x.index('GsFrame *from = &target;')
    hd,tl=x[:c],x[c:]
    hd=hd.replace('PACKET_COPY(','PKA(')
    if mode=='all': tl=tl.replace('PACKET_COPY(','PKB(')
    elif mode=='first': tl=tl.replace('PACKET_COPY(','PKB(',1).replace('PACKET_COPY(','PKA(')
    elif mode=='raster':   # from the texture words on
        q=hd.index('rw_sky2_raster_get_tex_words('); hd=hd[:q]+hd[q:].replace('PKA(','PKB('); tl=tl.replace('PACKET_COPY(','PKB(')
    x=hd+tl; return x[:INC]+'#define PKA(from) %s\n#define PKB(from) %s\n'%(B[a],B[b])+x[INC:]
for tx in ('bBAC','bABC'):
    for a in B:
        for b in B:
            for mode in ('all','first','raster'):
                for p in (('0T','xy','w'),('0T','xy','f')): W[(tx,a,b,mode,p)]=build(tx,a,b,mode,p)
R=run(W,10); print(sorted(R,key=lambda r:(r[0],r[1]))[:6]); print([r for r in R if r[0]==9999][:2])
