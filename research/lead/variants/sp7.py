from sp6 import *
f=W[N,'f0']; W={}
SG='void sound_positional_falloff(SoundVoice *v)\n{\n'
W[N,'g1']=rep(f,(SG,SG.replace('*v)','*voice)')+'    SoundVoice *v = 0;\n'),('    if (!v)\n        return;\n','    if (!voice)\n        return;\n    v = voice;\n'))
W[N,'g2']=rep(f,('v->position.x, v->position.y, v->position.z','POSN(v).x, POSN(v).y, POSN(v).z')).replace('#define SET_QUAD','#define POSN(v) (*(volatile RwV3d *)&(v)->position)\n#define SET_QUAD')
# the point goes through a pointer
W[N,'g3']=rep(f,('SET_QUAD(place, v->position.x, v->position.y, v->position.z, 0.0f);','{\n            RwV3d *from = &v->position;\n\n            SET_QUAD(place, from->x, from->y, from->z, 0.0f);\n        }'))
osweep(W)
