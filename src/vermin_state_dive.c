/* vermin_state_dive 0x143018: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the three matrix rows are copied by one inlined component-wise helper whose x and y are read into temps first (v3_set), and the VU0 length fills the frame's aligned step block through a pin to $2).
 * A diving vermin. The timer counts down 1/30 a update; while the player
 * (controlled_actor) is in sight the vermin steps `speed` units straight at it and faces along that
 * direction (matrix_from_direction); within 1.5 of it, the speed is zeroed and the timer set to 0.25.
 * The vermin is deleted once the timer is 0 or below (verified from the disassembly). */
#include "vermin.h"
#include "attach.h"
#include "cone.h"
#include "player.h"
#include "system.h"

/* length of a vector on VU0 as the original does inline (verified): the three floats go to a 16-byte-aligned
 * block through a pointer pinned to v0 (as the replays' VU0 distance does), the root comes back through cfc2 v0 */
static inline float vu0_length(float *v, RwV3d *a)
{
    register float *pa asm("$2");   /* nudge: a pointer pinned to v0 for the block, as the original reaches it; no
                                     * call between its set and its last use */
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
    char unknown_00[0x20];
    float timer;                 /* +0x20 */
    char unknown_24[0x0c];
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
    register Actor *actor asm("$16") = self;
    DiveData *d = (DiveData *)ACTOR_DATA(self);
    register Actor *player asm("$17") = controlled_actor;
    DiveFrame F;
    RwV3d *p, *tp, *fw;
    float len;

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
        /* nudge: the copy is written and never read; naming it keeps the block the original writes */
        __asm__ __volatile__("" : : "m"(F.forward));
        F.delta.x = F.to.x - F.from.x;
        F.delta.y = F.to.y - F.from.y;
        F.delta.z = F.to.z - F.from.z;
        len = vu0_length(F.step, &F.delta);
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
