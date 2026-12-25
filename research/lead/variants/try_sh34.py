from sh30 import *
V={}
L='counts->count / 3'
def acc(q,ix): return f'*out++ = shadow_triangles[{ix}].position[{q}];'
def body(incpos=None,form='i++'):
    return ' '.join(acc(q,form if q==incpos else 'i') for q in range(9))
F={}
for q in range(9): F[f'inc{q}']=f'for (i = 0; i < {L}; ) {{ {" ".join(acc(k,"i" if k<q else ("i++" if k==q else "i - 1")) for k in range(9))} }}'
F['next']=f'for (i = 0; i < {L}; i = next) {{ unsigned int next = i + 1; {body()} }}'
F['next2']=f'for (i = 0; i < {L}; i = next) {{ unsigned int next; {body()} next = i + 1; }}'
F['asn']=f'for (i = 0; i < {L}; i = i + 1) {{ {body()} }}'
F['dw']=f'i = 0; while (i < {L}) {{ {body()} i = i + 1; }}'
F['pre']=f'for (i = 0; (i + 1) <= {L}; i++) {{ {body()} }}'
F['m1']=f'for (i = 1; i <= {L}; i++) {{ {body().replace("[i]","[i - 1]")} }}'
F['tri']=f'for (i = 0; i < {L}; i++) {{ ShadowTriangle *tri = &shadow_triangles[i]; {body().replace("shadow_triangles[i].","tri->")} }}'
F['trif']=f'for (i = 0; i < {L}; i++) {{ float *p = shadow_triangles[i].position; {" ".join(f"*out++ = p[{q}];" for q in range(9))} }}'
F['trip']=f'for (i = 0; i < {L}; i++) {{ float *p = shadow_triangles[i].position; {" ".join("*out++ = *p++;" for q in range(9))} }}'
F['j']=f'for (i = 0; i < {L}; i++) {{ int j; for (j = 0; j < 9; j++) *out++ = shadow_triangles[i].position[j]; }}'
for vn in ('V1','V2'):
    pass
# vertices through a macro / inline
MAC={'cpy':'#define CPV(v) *out++ = (v)->x; *out++ = (v)->y; *out++ = (v)->z;\n','cpyd':'#define CPV(v) do { *out++ = (v)->x; *out++ = (v)->y; *out++ = (v)->z; } while (0);\n','cpv':'#define CPV(v) { RwV3d *_v = (v); *out++ = _v->x; *out++ = _v->y; *out++ = _v->z; }\n','inl':'static __inline__ float *cpv(float *out, RwV3d *v) { *out++ = v->x; *out++ = v->y; *out++ = v->z; return out; }\n#define CPV(v) out = cpv(out, v);\n','inl2':'static __inline__ void cpv(float **out, RwV3d *v) { *(*out)++ = v->x; *(*out)++ = v->y; *(*out)++ = v->z; }\n#define CPV(v) cpv(&out, v);\n','ref':'static __inline__ void put(float **out, float v) { **out = v; (*out)++; }\n#define CPV(v) put(&out, (v)->x); put(&out, (v)->y); put(&out, (v)->z);\n'}
pre={}
for mk_,m in MAC.items():
    F['m'+mk_]=f'for (i = 0; i < {L}; i++) {{ '+' '.join(f'CPV(&((TriV *)shadow_triangles)[i].v[{q}])' for q in range(3))+' }'; pre['m'+mk_]=m
    F['n'+mk_]=f'for (i = 0; i < {L}; i++) {{ '+' '.join(f'CPV((RwV3d *)&shadow_triangles[i].position[{3*q}])' for q in range(3))+' }'; pre['n'+mk_]=m
IT={'u':'unsigned int i;','i':'int i;'}
for (fk,f),(ik,it) in itertools.product(F.items(),IT.items()):
    for w in ('','b'):
        g=f if not w else '{ '+f.replace('for (i = 0;','for (i = 0;')+' }'
        if w: g=f'do {{ {f} }} while (0);'
        x=t[:a]+'    '+g+'\n'+t[b:]
        x=x.replace('    unsigned int i;\n','    '+it+'\n',1).replace('int shadow_receivers_instance(','typedef struct { RwV3d v[3]; char rest[12]; } TriV;\n'+pre.get(fk,'')+'int shadow_receivers_instance(',1)
        V[(n,fk+ik+w)]=x
if __name__=='__main__':
    R=dsweep(V,14); open('w/sh34.c','w').write(V[R[0][0]])
