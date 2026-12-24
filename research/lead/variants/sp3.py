from sp2 import *
C_=rep(B,('/* The listener\'s place and rows','''static __inline__ Quad quad_of(float x, float y, float z, float w)
{
    Quad q;

    q.x = x;
    q.y = y;
    q.z = z;
    q.w = w;
    return q;
}

/* The first three of a quad, copied as the 8 and 4 bytes they are (a 16-byte aligned point). */
typedef RwV3d AlignedPoint __attribute__((aligned(16)));
#define COPY_POINT(o, q) (*(AlignedPoint *)&(o) = *(AlignedPoint *)&(q))

/* The listener's place and rows'''),
('Quad ear = { LISTENER->eye.x, LISTENER->eye.y, LISTENER->eye.z, 0.0f };','Quad ear = quad_of(LISTENER->eye.x, LISTENER->eye.y, LISTENER->eye.z, 0.0f);'),
('Quad place = { v->position.x, v->position.y, v->position.z, 0.0f };','Quad place = quad_of(v->position.x, v->position.y, v->position.z, 0.0f);'),
('Quad side = { LISTENER->row0.x, LISTENER->row0.y, LISTENER->row0.z, 0.5f };','Quad side = quad_of(LISTENER->row0.x, LISTENER->row0.y, LISTENER->row0.z, 0.5f);'),
('Quad ahead = { LISTENER->row2.x, LISTENER->row2.y, LISTENER->row2.z, 1.0f };','Quad ahead = quad_of(LISTENER->row2.x, LISTENER->row2.y, LISTENER->row2.z, 1.0f);'),
('point = *(RwV3d *)&v->position;','COPY_POINT(point, v->position);'))
C_=re.sub(r'frame\.(\w+) = \*\(RwV3d \*\)&ears\.(\w+);',r'COPY_POINT(frame.\1, ears.\2);',C_)
C_=C_.replace('(sound_system.output_mode == 1 || sound_system.output_mode == 2)','(unsigned int)(sound_system.output_mode - 1) < 2') if 0 else C_
if __name__=='__main__': put(N,C_,'c')
