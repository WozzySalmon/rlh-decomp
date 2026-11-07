/* npc_state_melee 0x135008: melee state. On the clip's event frame it finds, among the characters (query filter 4) within 4 units and a 60 degree cone in front whose height span overlaps its own, the nearest, and sends it two hit messages 10 ({0x46, 0, 0} then {1, 12, 0}); otherwise it ends to state 4 when the clip is done, or turns toward its target at the stats' turn rate. */
#include "npc.h"
#include "actor_update.h"

void npc_state_melee(Actor *actor)
{
    Npc *npc = (Npc *)actor;

    if (actor_clip_on_event_frame(actor)) {
        RwV3d me = *(actor->attach ? actor_target_position(actor->attach) : &actor->pos);
        ActorQuery query;
        Actor *best = 0;
        float best_distance = 4.0f;
        float low = me.y;
        float high = me.y + actor->height;
        Actor *other;

        actor_query_around(&query, actor, 4.0f, 60.0f);
        actor_query_set_filter(&query, 4);
        while ((other = actor_query_iterate(&query)) != 0) {
            RwV3d there = *(other->attach ? actor_target_position(other->attach) : &other->pos);

            if (there.y + other->height < low || high < there.y)
                continue;
            {
                float d = vu0_distance(&me, &there);

                if (d < best_distance) {
                    best_distance = d;
                    best = other;
                }
            }
        }
        if (best) {
            int hit[3];

            hit[0] = 0x46; hit[1] = 0; hit[2] = 0;
            actor_send_message(best, actor, 10, (int)hit, 0);
            hit[0] = 1; hit[1] = 12; hit[2] = 0;
            actor_send_message(best, actor, 10, (int)hit, 0);
        }
    } else if (actor_clip_done(actor)) {
        npc->state = 4;
    } else if (npc->target) {
        Actor *t = npc->target;

        actor_turn_at_rate(actor, t->attach ? actor_target_position(t->attach) : &t->pos, 0, npc->stats->turn_rate);
    }
}
