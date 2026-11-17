/* vermin_state_orbit 0x142800: byte for byte the original's (match_check.py: MATCH, 2026-11-17, an empty scheduling barrier between the right row's y store and z load, with the up base and the tail call argument defined before it by empty asm outputs and the up row's x store addressed through the actor).
 * An orbiting vermin. On its first update (flag 2) it shares its creature's clump
 * texture (once ever). The timer counts up 1/30 a update; until 5 s its health is timer / 5 x max_health (at least
 * 2) and its scale timer / 5 x scale, after that max_health and 1. It steps to the orbit offset from its own
 * position (vermin_orbit_offset, speed x its scale, along the creature-side axes), pulled back to within 1.25 x
 * the creature's bounding radius of the creature, turns to face along its flat step, then runs vermin_update
 * (verified from the disassembly). */
#include "vermin.h"
#include "attach.h"
#include "model.h"
#include "player.h"
#include "maths.h"

OWN(0x40f84c, int vermin_texture_shared);

/* the vermin's own record (+0x168) as this function reads it (verified offsets) */
typedef struct OrbitData {
    char unknown_00[0x18];
    unsigned int max_health;     /* +0x18 */
    int armour;                  /* +0x1c */
    float timer;                 /* +0x20 */
    Actor *owner_creature;       /* +0x24 */
    float orbit_angle;           /* +0x28 */
    float orbit_step;            /* +0x2c */
    float speed;                 /* +0x30 */
    float scale;                 /* +0x34 */
} OrbitData;

typedef struct OrbitFrame {
    RwV3d cur; unsigned int pad_0c;
    RwV3d from; unsigned int pad_1c;
    RwV3d ownerpos; unsigned int pad_2c;
    RwV3d axis; unsigned int pad_3c;
    RwV3d side; unsigned int pad_4c;
    RwV3d off; unsigned int pad_5c;
    RwV3d delta;
    float step[4] __attribute__((aligned(16)));
    RwV3d pull; unsigned int pad_84;
    RwMatrix m;
    float speed;
} OrbitFrame;

/* length of a vector on VU0, filling the frame's aligned step block through a pointer pinned to v0 */
static inline float vu0_length(float *v, RwV3d *a)
{
    register float *pa asm("$2");
    float r;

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
        : "=f"(r) : "r"(pa) : "$2", "memory");
    return r;
}

/* d = *s with x in f0 and y in f1; z overwrites x, as the original's right row has it */
static __inline__ void v3_set_01(RwV3d *d, RwV3d *s, RwV3d *upd, Actor *arg)
{
    register float x asm("$f0") = s->x;
    register float y asm("$f1") = s->y;

    d->x = x; d->y = y;
    /* nudge: without this barrier the scheduler puts the right row's z load above its y store */
    asm volatile("");
    x = s->z;
    *(volatile float *)&d->z = x;
    /* nudge: keep the two addresses computed before the barrier live past it */
    asm volatile("" : : "r"(upd), "r"(arg));
}

/* d = *s with x in f1: it can then only be loaded after the row above frees f1.
 * base->up.x keeps the x store off the pinned up-row base, as the original has it. */
static __inline__ void v3_set_11(RwV3d *d, RwV3d *s, Actor *base)
{
    register float x asm("$f1") = *(volatile float *)&s->x;
    float y = s->y;

    base->up.x = x; d->y = y;
    d->z = s->z;
}

/* d = *s, one component at a time: x and y are read first, then stored, then z */
static __inline__ void v3_set(RwV3d *d, RwV3d *s)
{
    float x = s->x, y = s->y;

    d->x = x; d->y = y;
    d->z = s->z;
}

void vermin_state_orbit(Actor *actor)
{
    OrbitData *d = (OrbitData *)ACTOR_DATA(actor);
    Actor *owner;
    RwV3d *p, *rgt;
    register RwV3d *fwd asm("$19"); /* nudge: the original keeps the forward row base in s3 */
    OrbitFrame F;
    float age, reach, len;

    if (actor->flags & 2) {
        if (!vermin_texture_shared) {
            model_share_texture(d->owner_creature->anim->clump, actor->anim->clump);
            vermin_texture_shared = 1;
        }
    }
    { register float sum asm("$f0") = d->timer + 0.033333335f; /* nudge: the sum stays in f0, as the original has it */

      d->timer = sum;
      if (sum < 5.0f) {
          register int hp asm("$3"); /* nudge: the truncated int in v1, its sign-extended copy in v0 */
          hp = (int)(sum / 5.0f * (float)d->max_health);
          ACTOR_HEALTH(actor) = hp;
          if ((short)hp < 2)
              ACTOR_HEALTH(actor) = 2;
      } else {
          ACTOR_HEALTH(actor) = (short)d->max_health;
      } }
    age = d->timer;
    if (age < 5.0f)
        actor->model_scale = d->scale * age / 5.0f;
    else
        actor->model_scale = 1.0f;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    { float x = p->x;
      F.cur.x = x;
      F.cur.y = p->y;
      { float z = p->z;
        F.from.x = x;
        F.from.y = F.cur.y;
        F.cur.z = z;
        F.from.z = z; } }
    owner = d->owner_creature;
    p = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    F.ownerpos.x = p->x; F.ownerpos.y = p->y; F.ownerpos.z = p->z;
    F.cur.y = F.ownerpos.y;
    reach = d->owner_creature->bounding_radius * 1.25f;
    if (actor->attach) {
        RwMatrix *am;
        RwV3d *src;

        fwd = &actor->forward;
        am = path_point_position(actor->attach);
        F.axis.x = am->at.x;
        src = &am->at;
        F.axis.y = src->y; F.axis.z = src->z;
    } else {
        RwV3d *src;

        fwd = &actor->forward;
        F.axis.x = actor->forward.x;
        src = fwd;
        F.axis.y = src->y; F.axis.z = src->z;
    }
    rgt = &actor->right;
    if (actor->attach) {
        RwMatrix *am = path_point_position(actor->attach);

        { float x = am->right.x, y = am->right.y, z = am->right.z;

          F.side.z = -z; F.side.x = -x; F.side.y = -y; }
    } else {
        { float x = rgt->x, y = rgt->y, z = rgt->z;

          F.side.x = -x; F.side.y = -y; F.side.z = -z; }
    }
    F.speed = d->speed * actor->model_scale;
    vermin_orbit_offset(&F.off, &F.axis, &F.side, &d->orbit_angle, &d->orbit_step, &F.speed);
    F.cur.x = F.cur.x + F.off.x;
    F.cur.y = F.cur.y + F.off.y;
    F.cur.z = F.cur.z + F.off.z;
    F.delta.x = F.cur.x - F.ownerpos.x;
    F.delta.y = F.cur.y - F.ownerpos.y;
    F.delta.z = F.cur.z - F.ownerpos.z;
    len = vu0_length(F.step, &F.delta);
    if (reach < len) {
        float k = reach / len;

        F.pull.x = k * F.delta.x; F.pull.y = k * F.delta.y; F.pull.z = k * F.delta.z;
        F.step[0] = F.ownerpos.x + F.pull.x;
        F.step[1] = F.ownerpos.y + F.pull.y;
        F.step[2] = F.ownerpos.z + F.pull.z;
        F.cur.x = F.ownerpos.x + F.pull.x;
        F.cur.y = F.ownerpos.y + F.pull.y;
        F.cur.z = F.ownerpos.z + F.pull.z;
    }
    actor_set_body_position(actor, &F.cur);
    {
        float dx = F.cur.x - F.from.x;
        float dz = F.cur.z - F.from.z;
        float l = vu0_sqrt(dx * dx + dz * dz);

        F.axis.x = dx / l;
        F.axis.y = 0.0f;
        F.axis.z = dz / l;
    }
    matrix_from_direction(&F.m, &F.axis);
    {
    register RwV3d *upd asm("$2");
    register Actor *arg asm("$4");
    /* nudge: define both addresses before the barrier so they still fill the row loads' delay slots */
    asm("" : "=r"(upd) : "0"(&actor->up));
    asm("" : "=r"(arg) : "0"(actor));
    v3_set_01(&actor->right, &F.m.right, upd, arg);
    v3_set_11(upd, &F.m.up, actor);
    v3_set(&actor->forward, &F.m.at);
    vermin_update(arg);
    }
}
