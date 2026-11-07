/* npc_set_target 0x134180: sets a character's target and state 0x16; if it holds a gun and the target is within 1.0 in height, looks up the path node toward the target and stores it and its index. Returns whether a target was given. */
#include "npc.h"
#include "path.h"

static RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

int npc_set_target(Actor *actor, Actor *target)
{
    Npc *npc = (Npc *)actor;

    if (target != 0) {
        npc->state = 0x16;
        if (npc->weapon != 0) {
            RwV3d *from = position_of(actor);
            RwV3d *to = position_of(target);
            float dy = from->y - to->y;

            if (dy < 0.0f)
                dy = -dy;
            if (!(dy > 1.0f)) {
                PathNode *node;

                from = position_of(actor);
                to = position_of(target);
                node = path_node_run_actions2(from, to, -1, *(float *)((char *)actor + 0x130));
                ACTOR_ROUTE_NODE(actor) = node;
                if (node != 0)
                    npc->route_goal = *(unsigned short *)((char *)node + 0x1c);
            }
        }
    }
    npc->target = target;
    return target != 0;
}
