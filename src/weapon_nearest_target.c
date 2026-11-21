/* weapon_nearest_target 0x14a638: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the VU0
 * distance is maths.h's VU0_DISTANCE_T8_V0 on the function's aligned float[8], written out in the loop; 5 words
 * differed before). 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19.
 * The actor and candidate pointers are separate locals, and the loop entry is guarded by an if.
 * a homing projectile picks its target: the actor of kind 0x4b (the kind list at 0x33de94) nearest to the
 * projectile's position (the VU0 distance between the attach points); the record's homing_target (+0x94) is set to
 * it, 0 when the list is empty (verified from the words; the kind's role is open). */
#include "ammo.h"
#include "actor_kind.h"
#include "attach.h"
#include "maths.h"

/* The VU0 distance is written out in the loop on one 16-byte-aligned float[8] (verified: the words are the
 * original's); the position copies are read back from their slots. */
void weapon_nearest_target(Actor *ammo)
{
    RwV3d mine, c, a, b;
    RwV3d *q;
    RwV3d *p;
    Actor *cand;
    AmmoRecord *r;
    Actor *best;
    float v[8] __attribute__((aligned(16)));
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
            VU0_DISTANCE_T8_V0(d, v, a, b);
            if (d < best_dist) {
                best_dist = d;
                best = cand;
            }
        }
    }
    r->homing_target = best;
}
