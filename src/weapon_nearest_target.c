/* weapon_nearest_target 0x14a638: UNCHECKED (match_check.py: NO MATCH, 69 words differ, ours 91 words, original 93, 2026-11-09; the frame, the witness pointer to the record (hoisted to s4) and the initialisation order are the original's. What still differs is the register assignment: the original holds the actor in s0 and the candidate in s1, ours the other way round (the allocator takes the candidate, 16 refs over 50, before the actor, 4 over 12), which moves every use of either; and the loop's join, where ours lets the compiler merge the store and the next-candidate load into the branches where the original does not). a homing projectile picks its target: the actor of kind 0x4b (the kind list at 0x33de94) nearest to the projectile's position (the VU0 distance between the attach points); the record's homing_target (+0x94) is set to it, 0 when the list is empty (verified from the words; the kind's role is open). */
#include "ammo.h"
#include "attach.h"
#include "maths.h"

/* vu0_distance as this function inlines it: the root comes back through v0 ($2) (verified). */
static __inline__ float distance_v0(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float r;

    v[0] = a->x; v[1] = a->y; v[2] = a->z;
    v[4] = b->x; v[5] = b->y; v[6] = b->z;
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
        : "=f"(r) : "r"(v), "r"(v + 4) : "$2", "memory");
    return r;
}

void weapon_nearest_target(Actor *ammo)
{
    RwV3d mine;
    RwV3d *p;
    Actor *cand;
    AmmoRecord *r;
    Actor *best;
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
    for (cand = kind_lists[0x4b].first; cand != 0; cand = cand->next_of_kind) {
        RwV3d c, a, b;
        float d;

        if (cand->attach) {
            p = actor_target_position(cand->attach);
            c.x = p->x;
        } else {
            p = &cand->pos;
            c.x = p->x;
        }
        c.y = p->y;
        c.z = p->z;
        a.x = mine.x;
        a.y = mine.y;
        a.z = mine.z;
        b.x = c.x;
        b.y = c.y;
        b.z = c.z;
        d = distance_v0(&a, &b);
        if (d < best_dist) {
            best_dist = d;
            best = cand;
        }
    }
    r->homing_target = best;
}
