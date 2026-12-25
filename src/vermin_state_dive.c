/* vermin_state_dive 0x143018: byte for byte the original's (match_check.py: MATCH, 2026-11-20, the caller computes
 * the step block's pointer into a local passed to the VU0 helper, and the asm leaves $2 off its clobbers, so the
 * pointer takes v0 and the stack floats keep the original's registers). The three matrix rows are copied by one
 * inlined component-wise helper whose x and y are read into temps first (v3_set).
 * A diving vermin. The timer counts down 1/30 a update; while the player
 * (controlled_actor) is in sight the vermin steps `speed` units straight at it and faces along that
 * direction (matrix_from_direction); within 1.5 of it, the speed is zeroed and the timer set to 0.25.
 * The vermin is deleted once the timer is 0 or below (verified from the disassembly). */
#include "vermin.h"
#include "attach.h"
#include "cone.h"
#include "player.h"
#include "system.h"

/* length of a vector on VU0 as the original does inline (verified): the caller passes the frame's 16-byte-aligned
 * step block through a pointer, the root comes back through cfc2 v0. The block pointer's local live range in the
 * caller and the missing $2 clobber are what give the pointer v0 without a register pin. */
static inline float vu0_length(float *v, RwV3d *a)
{
    float *pa;   /* the caller's pointer local reaches the block through v0 */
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
        : "=f"(r) : "r"(pa) : "memory");
    return r;
}

/* d = *s, one component at a time: the original's vector copies are lwc1/swc1 pairs, not a struct move; x and
 * y are read first, so the two stores come after both loads as in the original. */
static __inline__ void v3_set(RwV3d *d, RwV3d *s)
{
    float x = s->x, y = s->y;

    d->x = x; d->y = y;
    d->z = s->z;
}

/* Stays here: the original's stack frame (sp offsets in the comments). */
/* the vermin's own record (+0x168) as this function reads it (verified offsets) */
typedef struct DiveData {
    int model_swap;              /* +0x00 (+0x168) Vermin.model_swap */
    int section;                 /* +0x04 (+0x16c) Vermin.section */
    char unknown_08[0x04];       /* +0x08 not read here */
    int template_type;           /* +0x0c (+0x174) Vermin.template_type */
    char unknown_10[0x04];       /* +0x10 not read here */
    int start_health;            /* +0x14 (+0x17c) Vermin.start_health */
    unsigned int max_health;     /* +0x18 (+0x180) Vermin.max_health */
    int armour;                  /* +0x1c (+0x184) Vermin.armour */
    float timer;                 /* +0x20 */
    Actor *owner_creature;       /* +0x24 (+0x18c) Vermin.owner_creature */
    float orbit_angle;           /* +0x28 (+0x190) Vermin.orbit_angle */
    float orbit_step;            /* +0x2c (+0x194) Vermin.orbit_step */
    float speed;                 /* +0x30 */
} DiveData;

typedef struct DiveFrame {
    RwV3d from;                  /* +0x00 the vermin's position */
    float pad_0c;
    RwV3d to;                    /* +0x10 the player's position */
    float pad_1c;
    RwV3d forward;               /* +0x20 the vermin's heading, copied and never read */
    float pad_2c;
    RwV3d delta;                 /* +0x30 to - from, then the unit direction */
    float pad_3c;
    float step[4] __attribute__((aligned(16)));   /* +0x40 the step; also the block the VU0 length reads */
    RwMatrix m;                  /* +0x50 */
} DiveFrame;

void vermin_state_dive(Actor *self)
{
    Actor *actor = self;
    DiveData *d = (DiveData *)ACTOR_DATA(self);
    Actor *player = controlled_actor;
    DiveFrame F;
    RwV3d *p, *tp, *fw;
    float len;
    float *pa;

    d->timer = d->timer - 0.033333335f;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    F.from.x = p->x; F.from.y = p->y; F.from.z = p->z;
    tp = player->attach ? actor_target_position(player->attach) : &player->pos;
    F.to.x = tp->x; F.to.y = tp->y; F.to.z = tp->z;
    if (line_of_sight(actor, player, 1, 0)) {
        if (actor->attach) {
            RwV3d *src = &path_point_position(actor->attach)->at;
            fw = &actor->forward;
            F.forward.x = src->x; F.forward.y = src->y; F.forward.z = src->z;
        } else {
            fw = &actor->forward;
            F.forward.x = fw->x; F.forward.y = fw->y; F.forward.z = fw->z;
        }
        F.delta.x = F.to.x - F.from.x;
        F.delta.y = F.to.y - F.from.y;
        F.delta.z = F.to.z - F.from.z;
        pa = F.step;
        len = vu0_length(pa, &F.delta);
        F.delta.x = F.delta.x / len;
        F.delta.y = F.delta.y / len;
        F.delta.z = F.delta.z / len;
        F.step[0] = d->speed * F.delta.x;
        F.step[1] = d->speed * F.delta.y;
        F.step[2] = d->speed * F.delta.z;
        F.from.x += F.step[0];
        F.from.y += F.step[1];
        F.from.z += F.step[2];
        actor_set_body_position(actor, &F.from);
        matrix_from_direction(&F.m, &F.delta);
        v3_set(&actor->right, &F.m.right);
        v3_set(&actor->up, &F.m.up);
        v3_set(&actor->forward, &F.m.at);
        if (len <= 1.5f) {
            d->speed = 0.0f;
            d->timer = 0.25f;
        }
    }
    if (d->timer <= 0.0f)
        actor_delete(actor);
}
