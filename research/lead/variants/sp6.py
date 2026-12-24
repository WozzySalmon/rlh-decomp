from sp5 import *
b=V[N,'ev00']
SQD=b[b.index('#define SET_QUAD'):b.index('/* The first three of a quad')]
nodo='''#define SET_QUAD(o, a, b, c, d) \\
    { \\
        Quad q; \\
        float w = (d); \\
        q.x = (a); \\
        q.y = (b); \\
        q.z = (c); \\
        q.w = w; \\
        (o) = q; \\
    }

'''
QF='''static __inline__ Quad quad_of(float x, float y, float z, float w)
{
    Quad q;

    q.x = x;
    q.y = y;
    q.z = z;
    q.w = w;
    return q;
}
'''
W={}
W[N,'f0']=b.replace(SQD,nodo)
W[N,'f1']=b.replace(SQD,nodo.replace('        float w = (d); \\\n','').replace('        q.w = w;','        float w = (d); \\\n        q.w = w;'))
W[N,'f2']=b.replace(SQD,nodo.replace('        float w = (d); \\\n','').replace('q.w = w','q.w = (d)'))
ch='q.w = q.w'
W[N,'f3']=W[N,'f0'].replace(E_[E_.index('    right = sqrtf(') if 0 else 0:0],'')
if __name__=='__main__': osweep(W)
