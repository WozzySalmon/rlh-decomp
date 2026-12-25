/* vermin_state_grow 0x142c78: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * A growing vermin. The timer counts up 1/30 a update; until 5 s its health
 * is timer / 5 x max_health (at least 2), after that max_health. It flies to the spot `scale` units
 * ahead of its creature (along the creature's forward axis), at most the armour record's float +8 per
 * update, facing back along its step (matrix_from_direction of the unit step it came by). Within 0.25 of
 * the spot, or nearer than that float, it tells the creature (message 0x4f) it has arrived
 * (verified from the disassembly). */
#include "vermin.h"
#include "attach.h"
#include "player.h"
#include "system.h"

/* this function's data record (+0x168) as it reads it */
typedef struct GrowData {
    int model_swap;              /* +0x00 (+0x168) Vermin.model_swap */
    int section;                 /* +0x04 (+0x16c) Vermin.section */
    char unknown_08[0x04];       /* +0x08 not read here */
    int template_type;           /* +0x0c (+0x174) Vermin.template_type */
    char unknown_10[0x04];       /* +0x10 not read here */
    int start_health;            /* +0x14 (+0x17c) Vermin.start_health */
    unsigned int max_health;     /* +0x18 */
    int armour;                  /* +0x1c (+0x184) Vermin.armour; not read here (verified layout) */
    float timer;                 /* +0x20 */
    Actor *owner_creature;       /* +0x24 */
    float orbit_angle;           /* +0x28 (+0x190) Vermin.orbit_angle */
    float orbit_step;            /* +0x2c (+0x194) Vermin.orbit_step */
    float speed;                 /* +0x30 (+0x198) Vermin.speed */
    float scale;                 /* +0x34 */
} GrowData;

/* length of a vector on VU0: the caller passes the aligned block's pointer as a local, so it takes v0 as in
 * the original; cfc2 writes $2 without naming it as clobbered, as in vermin_state_dive */
static inline float vu0_length(float *v, RwV3d *a)
{
    float *pa;
    float root;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(root) : "r"(pa) : "memory");
    return root;
}

/* unit vector on VU0 (vrsqrt), over the same aligned-block shape */
static inline void unit_vector(float *v, RwV3d *a)
{
    float *pa;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%1)\n\t"
        : "=m"(*v) : "r"(pa), "0"(*v) : "memory");
    a->x = v[0]; a->y = pa[1]; a->z = pa[2];
}

/* d = *s, one component at a time */
static __inline__ void copy_vec3(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void vermin_state_grow(Actor *self)
{
    Actor *actor = self;
    GrowData *d;
    Actor *owner;
    ActorArmor *armor;
    RwV3d *owner_pos, *p;
    RwV3d spot, to, step;  /* +0, +16, +32: reused across the phases */
    float max_step, scale, len, age, back[4] __attribute__((aligned(16)));
    int health;
    float *vptr;

    d = (GrowData *)ACTOR_DATA(actor);
    age = d->timer + 0.033333335f;
    d->timer = age;
    {
        unsigned short h;

        if (age < 5.0f) {
            health = (int)(age / 5.0f * (float)d->max_health);
            ACTOR_HEALTH(actor) = health;
            h = (unsigned short)health;
            if (!((short)h < 2))
                goto health_done;
            h = 2;
        } else {
            h = (unsigned short)d->max_health;
        }
        ACTOR_HEALTH(actor) = (short)h;
    }
health_done:

    owner = d->owner_creature;
    armor = ACTOR_ARMOR(owner);
    max_step = armor->run_speed;
    owner_pos = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    scale = d->scale;
    if (owner->attach) {
        copy_vec3(&step, &path_point_position(owner->attach)->at);
    } else {
        copy_vec3(&step, &owner->forward);
    }
    to.x = scale * step.x;
    to.y = scale * step.y;
    to.z = scale * step.z;
    {
        float ox = owner_pos->x, oy = owner_pos->y, oz = owner_pos->z;

        spot.z = oz + to.z;
        spot.x = ox + to.x;
        spot.y = oy + to.y;
    }
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    to.x = p->x; to.y = p->y; to.z = p->z;
    step.x = spot.x - to.x;
    step.y = spot.y - to.y;
    step.z = spot.z - to.z;
    vptr = back;
    len = vu0_length(vptr, &step);
    if (len < 0.25f || len < max_step) {
        actor_send_message(d->owner_creature, actor, 0x4f, 0, 0);
        return;
    }
    {
        float k = max_step / len;

        step.x = step.x * k;
        step.y = step.y * k;
        step.z = step.z * k;
    }
    back[0] = to.x; back[1] = to.y; back[2] = to.z;
    to.x += step.x;
    to.y += step.y;
    to.z += step.z;
    actor_set_body_position(actor, &to);
    {
        RwV3d face;
        RwMatrix m;
        float tmp[4] __attribute__((aligned(16)));
        float *vtmp;

        face.x = back[0] - to.x;
        face.y = 0.0f;
        face.z = back[2] - to.z;
        vtmp = tmp;
        unit_vector(vtmp, &face);
        matrix_from_direction(&m, &face);
        copy_vec3(&actor->right, &m.right);
        copy_vec3(&actor->up, &m.up);
        copy_vec3(&actor->forward, &m.at);
    }
}
