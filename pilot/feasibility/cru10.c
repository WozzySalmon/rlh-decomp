typedef struct { float x, y, z; } RwV3d;
typedef struct { RwV3d right; unsigned int flags; RwV3d up; unsigned int pad1; RwV3d at; unsigned int pad2; RwV3d pos; unsigned int pad3; } RwMatrix;
struct Anim { char p0[0x10]; int clip; char p14[0x1c - 0x14]; unsigned int frame; char p20[0x48 - 0x20]; float speed; char p4c[0x54 - 0x4c]; int f54; };
struct Def { char p0[0x24]; unsigned short getup_frame; char p26[0x2c - 0x26]; unsigned short push_frames; };
struct Help { char p0[8]; int *count; };
struct Ext {
    char p0[0x18]; unsigned int u18; char p1c[0xb4 - 0x1c]; int b4; char pb8[0xbc - 0xb8];
    int timed1; int timed2; char pc4[0xd4 - 0xc4]; int push; int d8; float t1; float t2; struct Help *help;
};
struct Creature {
    char p0[8]; unsigned int flags; char pc[0x24 - 0xc]; int type; char p28[0x50 - 0x28]; float f50;
    char p54[0x90 - 0x54]; RwV3d pos; char p9c[0xa4 - 0x9c]; int target; char pa8[0xd0 - 0xa8];
    struct Anim *anim; char pd4[0x168 - 0xd4]; struct Ext e; char p250[0x268 - 0x250];
    struct Def *def; short f26c; short p26e; int state; int next_state;
};
int actor_clip_done(struct Creature *);
RwV3d *actor_target_position(int);
void matrix_identity(RwMatrix *);
void vec3_mul_matrix(RwV3d *, RwMatrix *, RwV3d *);
void actor_grid_move(void *, struct Creature *);
void actor_turn_at_rate(struct Creature *, RwV3d *, int, float);
void actor_start_clip(struct Creature *, int, int);
int creature_get_up_clip(struct Creature *);
void creature_set_state(struct Creature *, int);
void creature_call_for_help(struct Creature *, int);
extern char g_grid[];
extern float sin_table[], cos_table[];
static int g_help_radius;
int *keep_help = &g_help_radius;

#define PI2 6.2831855f
static inline void vu0_normalize(float *v)
{
    __asm__ volatile(
        "lqc2 $vf5,0(%0)\n\t"
        "vmul.xyz $vf4,$vf5,$vf5\n\t"
        "vaddy.x $vf4,$vf4,$vf4\n\t"
        "vaddz.x $vf4,$vf4,$vf4\n\t"
        "vrsqrt Q,$vf0w,$vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5,$vf5,Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5,0(%0)\n\t" : : "r"(v) : "memory");
}

void creature_reaction_update(struct Creature *c, int light, int getup)
{
    struct Ext *e = &c->e;
    struct Help *h;
    int *count;
    int done;

    c->anim->f54 = 0;
    if (!actor_clip_done(c) && c->anim->frame < c->def->push_frames && e->push != 0) {
        RwV3d *cp = &c->pos;
        RwV3d *p;
        RwV3d pos, dir, off, look, look2;
        RwMatrix m;
        RwV3d axis;
        short s;
        int a, idx;
        float scale, rad;
        float lx, ly, lz;

        if (c->target) p = actor_target_position(c->target);
        else p = cp;
        pos.x = p->x; pos.y = p->y; pos.z = p->z;
        s = (short)e->push;
        scale = (float)(e->push >> 16) / 256.0f;
        a = s < 0 ? -s : s;
        rad = (float)a * PI2 / 2048.0f;
        matrix_identity(&m);
        idx = (int)(rad * 2048.0f / PI2) & 0x7ff;
        m.right.x = cos_table[idx]; m.right.y = 0; m.right.z = -sin_table[idx];
        m.up.x = 0; m.up.y = 1.0f; m.up.z = 0;
        m.at.x = sin_table[idx]; m.at.y = 0; m.at.z = cos_table[idx];
        axis.x = 1.0f; axis.y = 0; axis.z = 0;
        vec3_mul_matrix(&dir, &m, &axis);
        {
            float v[4] __attribute__((aligned(16)));
            float *vp = v;
            vp[0] = dir.x; vp[1] = dir.y; vp[2] = dir.z;
            vu0_normalize(vp);
            dir.x = vp[0]; dir.y = vp[1]; dir.z = vp[2];
        }
        off.x = dir.x * scale; off.y = dir.y * scale; off.z = dir.z * scale;
        look.x = pos.x; look.y = pos.y; look.z = pos.z;
        pos.x += off.x; pos.y += off.y; pos.z += off.z;
        if (s < 0) {
            lx = pos.x + dir.x; ly = pos.y + dir.y; lz = pos.z + dir.z;
        } else {
            lx = pos.x - dir.x; ly = pos.y - dir.y; lz = pos.z - dir.z;
        }
        look.x = lx; look.y = ly; look.z = lz;
        look2.x = look.x; look2.y = look.y; look2.z = look.z;
        c->pos.x = pos.x; c->pos.y = pos.y; c->pos.z = pos.z;
        c->flags |= 0x2000000;
        actor_grid_move(g_grid, c);
        actor_turn_at_rate(c, &look, 0, 7.5f);
    } else {
        if (c->type == 28 && actor_clip_done(c)) {
            e->push = 0;
            actor_start_clip(c, 20, 18);
        } else {
            e->push = 0;
        }
    }
    if (c->def->getup_frame < c->anim->frame) c->anim->speed = 1.0f;
    h = e->help;
    done = 0;
    count = h->count;
    if (!light) {
        if (e->timed1) {
            e->t1 -= 1.0f / 30.0f;
            if (e->t1 <= 0.0f) done = 1;
        }
        if (e->timed2) {
            e->t2 -= 1.0f / 30.0f;
            if (e->t2 <= 0.0f) done = 1;
        }
        if (!e->timed1 && !e->timed2) {
            if (actor_clip_done(c) || (c->type == 28 && c->anim->clip == 20)) done = 1;
        }
        if (c->f26c < *count) creature_call_for_help(c, g_help_radius);
    } else {
        if (actor_clip_done(c) || (c->type == 28 && c->anim->clip == 20)) done = 1;
    }
    if (done) {
        if (!light) {
            e->d8 = e->u18 * (e->b4 * 0.01f);
            e->t1 = 0;
            e->t2 = 0;
        }
        e->push = 0;
        if (getup) {
            int clip;
            c->state = 0x1800000b;
            clip = creature_get_up_clip(c);
            if (clip) {
                if (c->type == 28) actor_start_clip(c, clip, 6);
                else actor_start_clip(c, clip, 18);
                c->f50 = 1.0f;
                c->anim->speed = 2.0f;
            }
        } else {
            c->f50 = 1.0f;
            c->anim->speed = 1.0f;
            if (c->next_state != 0 && c->next_state != 0x8000026) creature_set_state(c, c->next_state);
            else creature_set_state(c, 13);
        }
    }
}
