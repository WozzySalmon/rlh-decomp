/* vermin_state_grow 0x142c78: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the health clamp shares one store tail, the axis copy's first component is pinned to f1, and the unit-vector helper writes x from the caller's slot but y/z through the pinned pointer).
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
    char unknown_00[0x18];
    unsigned int max_health;     /* +0x18 */
    char unknown_1c[0x04];
    float timer;                 /* +0x20 */
    Actor *owner_creature;       /* +0x24 */
    char unknown_28[0x0c];
    float scale;                 /* +0x34 */
} GrowData;

/* length of a vector on VU0: the three floats go to a 16-byte-aligned block through a pointer pinned to v0
 * (as the replays' VU0 distance does), the root comes back through cfc2 v0 */
static inline float vu0_length(float *v, RwV3d *a)
{
    register float *pa asm("$2");   /* nudge: the original reaches the block through v0, with no call inside */
    register float root asm("$f4"); /* nudge: the original's root is in f4 */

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
        : "=f"(root) : "r"(pa) : "$2", "memory");
    return root;
}

/* unit vector on VU0 (vrsqrt), over the same aligned-block shape */
static inline void unit_vector(float *v, RwV3d *a)
{
    register float *pa asm("$2");   /* nudge: the original reaches the block through v0, with no call inside */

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
        : "=m"(*v) : "r"(pa), "0"(*v) : "$2", "memory");
    a->x = v[0]; a->y = pa[1]; a->z = pa[2];
}

/* d = *s, one component at a time, x and y into temps first (as vermin_state_dive's rows) */
static __inline__ void v3_set(RwV3d *d, RwV3d *s)
{
    float x = s->x, y = s->y;

    d->x = x; d->y = y;
    d->z = s->z;
}

void vermin_state_grow(Actor *self)
{
    register Actor *actor asm("$18") = self;   /* nudge: the original's actor is in s2 */
    GrowData *d;
    Actor *owner;
    ActorArmor *armor;
    RwV3d *owner_pos, *owner_fwd, *p;
    RwV3d spot, to, step;  /* +0, +16, +32: reused across the phases */
    float max_step, scale, len, age, back[4] __attribute__((aligned(16)));
    int health;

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
    max_step = armor->field_08;
    owner_pos = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    scale = d->scale;
    if (owner->attach) {
        RwMatrix *m = path_point_position(owner->attach);
        register float ax asm("$f1") = m->at.x;   /* nudge: axis x in f1 */

        step.x = ax;
        owner_fwd = &m->at;
    } else {
        register float ax asm("$f1") = owner->forward.x;

        step.x = ax;
        owner_fwd = &owner->forward;
    }
    step.y = owner_fwd->y;
    step.z = owner_fwd->z;
    /* nudge: keep the axis copy's stores before the multiplies that read them back */
    asm volatile("" ::: "memory");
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
    len = vu0_length(back, &step);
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

        face.x = back[0] - to.x;
        face.y = 0.0f;
        face.z = back[2] - to.z;
        unit_vector(tmp, &face);
        matrix_from_direction(&m, &face);
        {
            RwV3d *right = &actor->right, *up = &actor->up, *fwd = &actor->forward;

            v3_set(right, &m.right);
            v3_set(up, &m.up);
            v3_set(fwd, &m.at);
        }
    }
}
