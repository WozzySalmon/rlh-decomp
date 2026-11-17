/* boss5e_turn_to_path 0x10bdc0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, pinning the attachment in a0 and reloading it inside each call arm puts the reloads in the branches delay slots, and per-load float barriers reproduce the side vector negation block).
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
    register RwV3d *tp asm("$16");   /* nudge: the original keeps the target's address in s0, the actor in s1 */
    RwV3d n __attribute__((aligned(16)));
    float dot, fy;
    int turned, clip;

    float mx, my, mz, qx, qy, qz, tx, ty, tz;
    register float ax asm("$f1");   /* nudge: the side vector is negated in f0..f2, as in the original */
    register float ay asm("$f2");
    register float az asm("$f0");
    register float ex asm("$f0");
    register float ey asm("$f2");
    register float ez asm("$f1");
    register void *att asm("$4");   /* nudge: keep the attachment pointer in a0 across the first test */
    void *att3;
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
        att3 = actor->attach;
    } else {
        q = &actor->pos;
        att3 = 0;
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
    if (att3) {
        m = (RwV3d *)path_point_position(att3);
        az = m->z;
        asm volatile("" : "+f"(az));   /* nudge: keep the three loads together */
        ax = m->x;
        asm volatile("" : "+f"(ax));   /* nudge: keep the three loads together */
        ay = m->y;
        asm volatile("" : "+f"(ay));   /* nudge: keep the three loads together */
        az = -az;
        ax = -ax;
        ay = -ay;
        n.z = az;
        n.x = ax;
        n.y = ay;
    } else {
        p = &actor->right;
        ex = p->x;
        asm volatile("" : "+f"(ex));   /* nudge: keep the three loads together */
        ez = p->z;
        asm volatile("" : "+f"(ez));   /* nudge: keep the three loads together */
        ay = p->y;
        asm volatile("" : "+f"(ay));   /* nudge: keep the three loads together */
        ex = -ex;
        ez = -ez;
        ay = -ay;
        n.x = ex;
        n.z = ez;
        n.y = ay;
    }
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
