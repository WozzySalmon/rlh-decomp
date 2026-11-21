/* boss5e_turn_to_path 0x10bdc0: UNCHECKED (match_check.py: NO MATCH, 54 words differ, ours 133 words,
 * original 134; the side vector's negated y takes f4 and its stack store folds into the dot product, where the
 * original keeps y in f2 and reloads the slot). Reusing the attachment for the second attach test puts its reload
 * in the branch's delay slot without a pin, and writing the negated x/z values straight into the vector removes
 * the extra a0 clear. The forced match's notes: pinning the attachment in a0 and reloading it inside each call
 * arm put the reloads in the branches delay slots, and a float barrier after each y load reproduced the side
 * vector negation block.
 * Turns boss 0x5e toward a path point at its
 * armour record's turn rate (+0x10) with actor_turn_at_rate (`away` is
 * passed on), at the boss's own height, and returns that result. Then picks
 * the clip by which side the point is on: the dot of the unit flat
 * direction to it with the negated right axis (+0x60, or the attachment's
 * first matrix row) is under 0.001 in size: clip 229; negative: 150;
 * otherwise 151; starting it (mode 1) unless it is already the lower
 * clip (verified). */
#include "boss.h"
#include "camera_actor.h"
#include "creature_update.h"

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words). */
static __inline__ void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(v));
}



int boss5e_turn_to_path(Creature *creature, RwV3d *point, int away)
{
    Actor *actor = (Actor *)creature;
    RwV3d toward, dir, *p, *q, *m, *pn;
    RwV3d *tp;
    RwV3d n __attribute__((aligned(16)));
    float dot;
    int turned, clip;

    float qx, qy, qz, tx, ty, tz;
    float ax;
    float ay;
    float az;
    float ex;
    float ez;
    void *att;
    att = actor->attach;
    if (att) {
        p = actor_target_position(att);
        att = actor->attach;
    } else
        p = &actor->pos;
    tp = &toward;
    toward.y = p->y;
    toward.x = point->x;
    toward.z = point->z;
    if (att) {
        q = actor_target_position(att);
        att = actor->attach;
    } else {
        q = &actor->pos;
        att = 0;
    }
    pn = &n;
    tx = tp->x;
    qx = q->x;
    ty = tp->y;
    qy = q->y;
    tz = tp->z;
    qz = q->z;
    dir.x = tx - qx;
    dir.y = ty - qy;
    dir.z = tz - qz;
    n.x = dir.x;
    pn->y = dir.y;
    pn->z = dir.z;
    unit_vector(pn);
    dir.x = n.x;
    dir.y = pn->y;
    dir.z = pn->z;
    if (att) {
        m = (RwV3d *)path_point_position(att);
        az = -m->z;
        ax = -m->x;
        ay = -m->y;
        n.z = az;
        n.x = ax;
    } else {
        p = &actor->right;
        ex = -p->x;
        ez = -p->z;
        ay = -p->y;
        n.x = ex;
        n.z = ez;
    }
    n.y = ay;
    dot = n.x * dir.x + n.y * dir.y + n.z * dir.z;
    turned = actor_turn_at_rate(actor, &toward, away, creature->armor->field_10);
    if (__builtin_fabsf(dot) < 0.001f)
        clip = 229;
    else if (0.0f <= dot)
        clip = 151;
    else
        clip = 150;
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 1);
    return turned;
}
