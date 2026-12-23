/* actor_find_target 0x196048: picks a target for `self` among the actors of
 * the classes in `cls` (an actor search around it, range = the larger of its
 * armour's near range and twice the sight range, at most `range`; 12 when
 * flag 8). `prefer` (may be 0) is kept while it can still be targeted (and,
 * without flag 1, is inside the view cone). `flag` bits: 1 prefer another
 * actor than `prefer` for the in-cone pick, 2 ignore the "behind" result of
 * the cone test, 8 short range; the rest go to actor_can_target.
 * The result is the farther-but-seen in-cone pick when flag 1 finds one,
 * else the nearest in-cone actor, else the nearest seen outside the cone,
 * else `prefer` (0 when it is already a type 0x4000007 mid-action).
 * Declared with an Actor * first argument (player.h and the creature files
 * declare it with their own record types).
 * Written from the disassembly; the roles are inferred.
 * The original reads $f27 as its caller left it when `prefer` is 0 (its
 * distance to the preferred actor stays unset; verified from the
 * disassembly, trap 13), so `prefer_dist` is declared unset here too. */
#include "actor.h"
#include "actor_update.h"
#include "cone.h"
#include "gameplay.h"
#include "maths.h"

/* The distance of this file: one 16-byte-aligned float[8], the two points copied into it through a
 * pointer pinned to v0, so the caller's copies are read back out of their stack slots and the stores base
 * off the first vector's address (4(v0), 16(v0), 20(v0), 24(v0)); the root's bits come back through $2
 * (the original's cfc2 v0, $vi22; maths.h's vu0_distance uses $8). */
static __inline__ float target_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    register float *pa asm("$2");   /* nudge: the original reaches the first vector through v0 */
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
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
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

Actor *actor_find_target(Actor *self, int cls, Actor *prefer, int flag, float angle, float range)
{
    float dist, reply;
    int behind;
    float best_far_dist = 1e16f;     /* f24: nearest seen actor outside the cone */
    float best_alt_dist = 1e16f;     /* f26: nearest in-cone actor */
    float best_cone_dist = 1e16f;    /* f25: nearest in-cone actor (flag 1 pick) */
    Actor *best_far = 0, *best_cone = 0, *best_alt = 0;
    float reach, prefer_dist;
    ActorArmor *armor;
    Actor *cand;
    RwV3d a, b;

    if (flag & 8) {
        reach = 12.0f;
    } else {
        reach = (float)((ActorArmor *)ACTOR_ARMOR(self))->field_14;
        if (reach < (float)(((ActorArmor *)ACTOR_ARMOR(self))->field_1c << 1))
            reach = (float)((ActorArmor *)ACTOR_ARMOR(self))->field_1c * 2.0f;
    }
    if (range < reach)
        reach = range;

    if (prefer != 0) {
        int can = actor_can_target(reach, self, prefer, &dist, flag);

        int not_flag1 = !(flag & 1);

        if (not_flag1 && actor_in_view_cone(angle, self, prefer, 0)) {
            if (can != 0)
                return prefer;
            prefer = 0;
        } else if (can == 0) {
            prefer = 0;
        } else {
            RwV3d *p, *q;

            p = self->attach ? actor_target_position(self->attach) : &self->pos;
            a.x = p->x;
            a.y = p->y;
            a.z = p->z;
            q = prefer->attach ? actor_target_position(prefer->attach) : &prefer->pos;
            b.x = q->x;
            b.y = q->y;
            b.z = q->z;
            prefer_dist = target_distance(&a, &b);
        }
    }

    {
    ActorQuery query;

    actor_query_around(&query, self, reach, 0.0f);
    actor_query_set_filter(&query, cls);
    actor_query_set_options(&query, 4);

    while ((cand = actor_query_iterate(&query)) != 0) {
        int in_cone, seen;
        float sight, wide;

        if (actor_can_target(reach, self, cand, &dist, flag) == 0)
            continue;
        armor = (ActorArmor *)ACTOR_ARMOR(self);
        behind = 0;
        in_cone = dist <= (float)armor->field_14;
        sight = (float)armor->field_1c;
        reply = 0.0f;
        actor_send_message(cand, self, 0x39, (int)&reply, 0);
        sight = sight * reply;
        armor = (ActorArmor *)ACTOR_ARMOR(self);
        wide = sight;
        if (!((float)armor->field_14 < sight))
            wide = (float)armor->field_14;
        seen = dist <= sight;
        if (in_cone && angle < 360.0f)
            in_cone = actor_in_view_cone(angle, self, cand, &behind);
        if (flag & 2)
            behind = 0;
        if (cand->kind == 6) {
            if (ACTOR_FIELD(cand, int, 0x1dc) == 0)
                dist = dist + wide;
            else if (ACTOR_FIELD(cand, Actor *, 0x27c) == self)
                dist = dist - wide;
        } else if (self != controlled_actor) {
            if (ACTOR_FIELD(cand, Actor *, 0x27c) == self)
                dist = dist - wide;
        }
        if (in_cone) {
            if (dist < best_alt_dist) {
                best_alt = cand;
                best_alt_dist = dist;
            }
            if ((flag & 1) && cand != prefer && prefer_dist <= dist && dist < best_cone_dist) {
                best_cone = cand;
                best_cone_dist = dist;
            }
        } else if (seen || behind != 0) {
            if (dist < best_far_dist) {
                best_far = cand;
                best_far_dist = dist;
            }
        }
    }
    }
    if (best_cone == 0)
        best_cone = best_alt;
    if (best_cone != 0)
        best_far = best_cone;
    if (best_far != 0)
        return best_far;
    if (prefer != 0 && ACTOR_FIELD(prefer, int, 0x270) == 0x4000007)
        return 0;
    return prefer;
}
