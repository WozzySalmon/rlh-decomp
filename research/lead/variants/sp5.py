from sp4 import *
E_=rep(D_,('/* x between lowest and highest','static __inline__ int has_place(SoundVoice *v)\n{\n    return BIT_84(v, 25);\n}\n\n/* x between lowest and highest'),('if (BIT_84(v, 25) == 1)','if (has_place(v) == 1)'))
QW='        q.w = (d); \\\n'
Q1={'0':QW,'v':'        { float w = (d); q.w = w; } \\\n'}
Q2={'0':(),'u':('BIT_84(v, 25);\n}','BIT_84(v, 25);\n}')}
SQ='                right = sqrtf((*(volatile float *)&side.x + 1.0f) * 0.5f);\n                left = sqrtf((1.0f - *(volatile float *)&side.x) * 0.5f);\n'
assert SQ in E_
Q3={'0':SQ,'p':'                {\n                    volatile float *along = &side.x;\n\n                    right = sqrtf((*along + 1.0f) * 0.5f);\n                    left = sqrtf((1.0f - *along) * 0.5f);\n                }\n',
'r':'                right = sqrtf((side.x + 1.0f) * 0.5f);\n                left = sqrtf((1.0f - side.x) * 0.5f);\n',
's':'                do {\n                    right = sqrtf((side.x + 1.0f) * 0.5f);\n                } while (0);\n                do {\n                    left = sqrtf((1.0f - side.x) * 0.5f);\n                } while (0);\n'}
Q4={'0':'','z':1}
V={}
for a,x in Q1.items():
    for c,y in Q3.items():
        for d in '0z':
            t=rep(E_,(QW,x),(SQ,y))
            if d=='z': t=t.replace(', 0.0f);\nSET',', 0.0f);\nSET'); t=re.sub(r'(SET_QUAD\((?:ear|place),.*), 0\.0f\);',r'\1, none);',t); t=rep(t,('    float scaled;\n','    float scaled;\n    float none = 0.0f;\n'))
            V[N,'e'+a+c+d]=t
if __name__=='__main__': osweep(V)
