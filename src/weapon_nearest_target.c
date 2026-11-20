/* weapon_nearest_target 0x14a638: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 93 words, original
 * 93; the second VU0 operand's address and the best candidate swap saved registers (s3 / s2 where the original has
 * s2 / s3); 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19; the orders
 * of the declarations and assignments don't change it). The VU0 distance is written out in the loop with its
 * operand pointers set before the loop, the actor and candidate pointers are separate locals, and the loop entry
 * is guarded by an if.
 * a homing projectile picks its target: the actor of kind 0x4b (the kind list at 0x33de94) nearest to the
 * projectile's position (the VU0 distance between the attach points); the record's homing_target (+0x94) is set to
 * it, 0 when the list is empty (verified from the words; the kind's role is open). */
#include "ammo.h"
#include "actor_kind.h"
#include "attach.h"
#include "maths.h"

/* The VU0 distance is written out in the loop (verified: the words are the original's): one 16-byte-aligned
 * float[8], its operands copied into it through a pointer set before the loop (s0), so the position copies are
 * read back from their slots; the second operand's address is pinned to s2 (callee-saved, so it holds across the
 * call to actor_target_position). */
void weapon_nearest_target(Actor *ammo)
{
    RwV3d mine, c, a, b;
    RwV3d *q;
    RwV3d *p;
    Actor *cand;
    AmmoRecord *r;
    Actor *best;
    float v[8] __attribute__((aligned(16)));
    float *pb;
    float *pa;
    float best_dist;

    if (ammo->attach)
        p = actor_target_position(ammo->attach);
    else
        p = &ammo->pos;
    mine.x = p->x;
    mine.y = p->y;
    mine.z = p->z;
    r = &((Ammo *)ammo)->r;
    best = 0;
    best_dist = 1e37f;
    cand = kind_lists[KIND_BOGUSACTOR_4B].first;
    if (cand != 0) {
        pa = v;
        pb = v + 4;
    for (; cand != 0; cand = cand->next_of_kind) {
        float d;

        q = cand->attach ? actor_target_position(cand->attach) : &cand->pos;
        c.x = q->x;
        c.y = q->y;
        c.z = q->z;
        a.x = mine.x;
        a.y = mine.y;
        a.z = mine.z;
        b.x = c.x;
        b.y = c.y;
        b.z = c.z;
        v[0] = a.x; pa[1] = a.y; pa[2] = a.z;
        pa[4] = b.x; pa[5] = b.y; pa[6] = b.z;
        __asm__ __volatile__(
            "lqc2 $vf4, 0(%1)\n\t"
            "lqc2 $vf5, 0(%2)\n\t"
            "vsub.xyz $vf5, $vf5, $vf4\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vsqrt Q, $vf4x\n\t"
            "vwaitq\n\t"
            "cfc2 $2, $vi22\n\t"
            "mtc1 $2, %0"
            : "=f"(d) : "r"(pa), "r"(pb) : "$2", "memory");
        if (d < best_dist) {
            best_dist = d;
            best = cand;
        }
    }
    }
    r->homing_target = best;
}
