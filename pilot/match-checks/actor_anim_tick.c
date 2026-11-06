typedef struct { float x, y, z; } V3;
typedef struct { V3 right; int f0; V3 up; int f1; V3 at; int f2; V3 pos; int f3; } Mat;
struct ClipRec { char p0[56]; int events; };
struct AnimInst { char p0[20]; int lower_on; int p24[2]; struct ClipRec *lower; char p36[84 - 36]; int upper_on; int p88[2]; struct ClipRec *upper; };
struct Actor {
    char p0[8]; unsigned int flags8; unsigned int flags; char p10[0x50 - 0x10]; float root_scale;
    char p54[0x60 - 0x54]; Mat m; V3 pos; char p9c[0xa4 - 0x9c]; int parent; char pa8[0xd0 - 0xa8];
    struct AnimInst *anim; char pd4[0xf0 - 0xd4]; V3 move; char pfc[0x27c - 0xfc]; struct Actor *orbit; V3 orbit_point;
};
void anim_update(struct AnimInst *, V3 *, unsigned char *);
V3 *actor_target_position(int);
Mat *path_point_position(int);
float atan2f(float, float);
void actor_clip_events(struct Actor *, int);
extern float sin_table[], cos_table[];
static inline float vu0_sqrt(float x)
{
    float r;
    __asm__ volatile("mfc1 $8,%1\n\tqmtc2 $8,$vf1\n\tvsqrt Q,$vf1x\n\tvwaitq\n\tcfc2 $8,$vi22\n\tmtc1 $8,%0" : "=f"(r) : "f"(x) : "$8");
    return r;
}

void actor_anim_tick(struct Actor *a)
{
    V3 d;
    unsigned char ev;
    if (!a->anim) return;
    anim_update(a->anim, &d, &ev);
    if (ev & 1) {
        float s = a->root_scale;
        if (s != 0.0f) { d.x *= s; d.y *= s; d.z *= s; }
        if (a->flags & 0x40000000) {
            V3 p, c, off, n, ofs;
            V3 *q = a->parent ? actor_target_position(a->parent) : &a->pos;
            float r, ang, cs, sn;
            int idx;
            p.x = q->x; p.y = q->y; p.z = q->z;
            if (a->orbit) {
                V3 *o = a->orbit->parent ? actor_target_position(a->orbit->parent) : &a->orbit->pos;
                c.x = o->x; c.y = o->y; c.z = o->z;
            } else {
                c.x = a->orbit_point.x; c.y = a->orbit_point.y; c.z = a->orbit_point.z;
            }
            off.x = p.x - c.x; off.y = p.y - c.y; off.z = p.z - c.z;
            r = vu0_sqrt(off.x * off.x + off.z * off.z);
            ang = atan2f(off.z, off.x);
            ang += d.x / r;
            r -= d.z;
            off.y += d.y;
            n.y = c.y + off.y;
            idx = (int)(ang * 2048.0f / 6.2831855f) & 0x7ff;
            a->flags &= ~0x40000000;
            off.x = r * cos_table[idx];
            off.z = r * sin_table[idx];
            n.x = c.x + off.x;
            n.z = c.z + off.z;
            ofs.x = n.x - p.x; ofs.y = n.y - p.y; ofs.z = n.z - p.z;
            a->move.x = ofs.x; a->move.y = ofs.y; a->move.z = ofs.z;
        } else if (a->flags & 0x400000) {
            float v[4] __attribute__((aligned(16)));
            float len;
            v[0] = d.x; v[1] = d.y; v[2] = d.z;
            __asm__ volatile("lqc2 $vf5,0(%1)\n\tvmul.xyz $vf4,$vf5,$vf5\n\tvaddy.x $vf4,$vf4,$vf4\n\tvaddz.x $vf4,$vf4,$vf4\n\tvsqrt Q,$vf4x\n\tvwaitq\n\tcfc2 $2,$vi22\n\tmtc1 $2,%0" : "=f"(len) : "r"(v) : "$2", "memory");
            a->flags &= ~0x400000;
            a->move.x *= len; a->move.y *= len; a->move.z *= len;
        } else {
            Mat *m = a->parent ? path_point_position(a->parent) : &a->m;
            V3 w;
            w.x = d.x * m->right.x + d.y * m->up.x + d.z * m->at.x;
            w.y = d.x * m->right.y + d.y * m->up.y + d.z * m->at.y;
            w.z = d.x * m->right.z + d.y * m->up.z + d.z * m->at.z;
            if (a->flags & 0x800000) {
                a->flags &= ~0x800000;
                a->move.x += w.x; a->move.y += w.y; a->move.z += w.z;
            } else {
                a->move.x = w.x; a->move.y = w.y; a->move.z = w.z;
            }
        }
    } else if ((ev & 2) && !(a->flags & 0x800000)) {
        a->move.x = 0; a->move.y = 0; a->move.z = 0;
    }
    if (ev & 4) a->flags8 &= ~0x400000;
    if (a->anim->lower_on && a->anim->lower->events) actor_clip_events(a, 0);
    if (a->anim->upper_on && a->anim->upper->events) actor_clip_events(a, 1);
}
