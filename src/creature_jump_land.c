/* creature_jump_land 0x116a10: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 151 words, original 151;
 * the landing vector is copied through stack slots where the original stores it through a pointer in v0, and two
 * floats swap f1 and f2; 2026-11-20: was a forced match, its register pin dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the vector copies are component by component (v3_set, and x of forward
 * stored off the actor), the unit-vector slot is filled and read back through a float pointer pinned to v0
 * (nudge), the dead branch is the if arm, and flags and flags2 are tested as one 64-bit word through a union view
 * (it keeps the order with the 32-bit clear without a barrier).
 * Ends a creature's jump. Puts it at the
 * floor height of its jump record, faces it along its flat forward (the
 * attachment's first row +0x20 when attached) with matrix_from_direction,
 * frees the record, and gives it CREATURE_STATE_IDLE and clip 17 if it is alive or
 * the dead state if not; clears flags 0x60000 and 0x80000, root scale 1.0,
 * collision parameter back on, and re-enables gravity when flag 0x10 or
 * flags2 0x10000000 is set (verified; the checks of null creature, model
 * and record return at once). */
#include "creature.h"
#include "script_actions.h"
#include "player.h"
#include "camera_actor.h"
#include "attach.h"

/* The flags word and flags2 after it, read together as one 64-bit word (a union, so the 32-bit and 64-bit accesses stay in order). */
typedef union FlagsView {
    unsigned int w;
    unsigned long long q;
} FlagsView;

/* d = *s, one component at a time (the original's copies of a vector are lwc1/swc1 pairs, not a struct move). */
static __inline__ void v3_set(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* The unit vector of *v on VU0, on a copy in an aligned scratch slot reached through a register, and back
 * (as camera_vu0_normalize, but the copy's pointer is a variable of its own: the original's stores go through it). */
static __inline__ void unit_vector(RwV3d *v)
{
    float slot[4] __attribute__((aligned(16)));
    float *t;

    t = slot;

    t[0] = v->x;
    t[1] = v->y;
    t[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(t) : "memory");
    v->x = t[0];
    v->y = t[1];
    v->z = t[2];
}

void creature_jump_land(Creature *creature)
{
    Actor *actor = (Actor *)creature;
    RwV3d *fwd;
    JumpRecord *rec;
    RwV3d pos, *p;
    RwMatrix m;
    RwV3d dir;

    if (!creature)
        return;
    if (!actor->anim)
        return;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x; pos.y = p->y; pos.z = p->z;
    rec = (JumpRecord *)creature->partner;
    if (!rec)
        return;
    actor->anim->rate = 1.0f;
    actor->flags |= 0x2000000;
    pos.y = rec->floor_y;
    v3_set(&actor->pos, &pos);
    if (actor->attach) {
        fwd = &actor->forward;
        p = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
        dir.x = p->x; dir.y = p->y; dir.z = p->z;
    } else {
        fwd = &actor->forward;
        dir.x = fwd->x; dir.y = fwd->y; dir.z = fwd->z;
    }
    dir.y = 0.0f;
    unit_vector(&dir);
    matrix_from_direction(&m, &dir);
    v3_set(&actor->right, &m.right);
    v3_set(&actor->up, &m.up);
    actor->forward.x = m.at.x;
    fwd->y = m.at.y;
    fwd->z = m.at.z;
    rec->creature = 0;
    if (creature->health <= 0) {
        creature_enter_dead_state(creature);
    } else {
        creature->state = CREATURE_STATE_IDLE;
        actor_start_clip(actor, 1, 17);
    }
    actor->flags &= ~0x60000u;
    actor->anim->root_scale = 1.0f;
    body_set_collision_param(actor, 1);
    ((FlagsView *)&actor->flags)->w &= ~0x80000u;
    if (((FlagsView *)&actor->flags)->q & 0x1000000000000010ULL)
        actor_enable_gravity(actor);
}
