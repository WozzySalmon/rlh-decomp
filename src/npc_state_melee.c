/* npc_state_melee 0x135008: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the VU0 distance is
 * written out in the loop with its two operand addresses pinned and set before the loop (s1, s5), the query and
 * the position copies declared so the frame order comes out, best and best_distance assigned after the query call,
 * and the first hit value pinned to v0).
 * Melee state. On the clip's event frame it finds, among the characters (query filter 4) within 4 units and a 60
 * degree cone in front whose height span overlaps its own, the nearest, and sends it two hit messages 10 ({0x46,
 * 0, 0} then {1, 12, 0}); otherwise it ends to state 4 when the clip is done, or turns toward its target at the
 * stats' turn rate. */
#include "npc.h"
#include "actor_update.h"

/* The VU0 distance is written out in the loop (verified: the words are the original's): one 16-byte-aligned
 * float[8], its operands copied into it through a pointer pinned to s1 and set before the loop, so the position
 * copies are read back from their slots; the second operand's address is pinned to s5. Both are callee-saved,
 * so they hold across the loop's calls. */
void npc_state_melee(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    RwV3d me;
    ActorQuery query;
    Actor *best;
    float best_distance;
    float low, high;
    Actor *other;
    RwV3d *p;

    if (actor_clip_on_event_frame(actor)) {
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        me.x = p->x; me.y = p->y; me.z = p->z;
        actor_query_around(&query, actor, 4.0f, 60.0f);
        best = 0;
        best_distance = 4.0f;
        actor_query_set_filter(&query, 4);
        low = me.y;
        high = me.y + actor->height;
        {
            RwV3d there, a, b;
            float v[8] __attribute__((aligned(16)));
            register float *pb asm("$21");   /* nudge: the original keeps the second operand's address in s5 */
            register float *pa asm("$17");   /* nudge: the original reaches the first vector through s1, set before the loop */

            pa = v;
            pb = v + 4;
            while ((other = actor_query_iterate(&query)) != 0) {
                float d;

                p = other->attach ? actor_target_position(other->attach) : &other->pos;
                there.x = p->x; there.y = p->y; there.z = p->z;
                if (there.y + other->height < low || high < there.y)
                    continue;
                a.x = me.x; a.y = me.y; a.z = me.z;
                b.x = there.x; b.y = there.y; b.z = there.z;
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
                if (d < best_distance) {
                    best_distance = d;
                    best = other;
                }
            }
        }
        if (best) {
            int hit[3];
            register int first asm("$2");   /* nudge: the original's first hit value lands in v0 */

            hit[0] = 0x46; hit[1] = hit[2] = 0;
            actor_send_message(best, actor, 10, (int)hit, 0);
            first = 1;
            hit[0] = first;
            hit[1] = 12;
            hit[2] = 0;
            actor_send_message(best, actor, 10, (int)hit, 0);
        }
    } else if (actor_clip_done(actor)) {
        npc->state = 4;
    } else if (npc->target) {
        Actor *t = npc->target;

        actor_turn_at_rate(actor, t->attach ? actor_target_position(t->attach) : &t->pos, 0, npc->stats->turn_rate);
    }
}
