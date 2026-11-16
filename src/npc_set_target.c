/* npc_set_target 0x134180: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the positions are call
 * expressions, not locals (each result is a short-lived temp that only survives the second call), the data block
 * is read by byte offset off actor+0x168, and the state store is shared after the weapon block).
 * Sets a character's target and state 0x16; if it holds a gun and the target is within 1.0 in height, looks up the
 * path node toward the target and stores it and its index. Returns whether a target was given. */
#include "npc.h"
#include "path.h"

int npc_set_target(Actor *actor, Actor *target)
{
    /* The character's data block read by byte offset: the original builds the
     * block address (actor +0x168) once and reads the weapon (+0x74) and
     * route goal (+0x24) off it, where naming the Npc fields gives absolute
     * offsets off `actor`. */
    char *d = ACTOR_DATA(actor);
    Npc *npc = (Npc *)actor;

    if (target != 0) {
        if (*(Actor **)(d + 0x74) != 0) {
            /* The points are written as expressions, not kept in locals: the
             * original calls actor_target_position again for the node lookup,
             * and each of its two position results is a short-lived temporary
             * that only has to survive the second call. Each temporary then
             * takes s2 and `target`, live over the whole function, takes s1. */
            float dy = (actor->attach ? actor_target_position(actor->attach) : &actor->pos)->y
                     - (target->attach ? actor_target_position(target->attach) : &target->pos)->y;

            if (!(__builtin_fabsf(dy) > 1.0f)) {
                PathNode *node = path_node_run_actions2(
                    actor->attach ? actor_target_position(actor->attach) : &actor->pos,
                    target->attach ? actor_target_position(target->attach) : &target->pos,
                    -1, actor->bounding_radius);

                ACTOR_ROUTE_NODE(actor) = node;
                if (node != 0)
                    *(int *)(d + 0x24) = *(unsigned short *)((char *)node + 0x1c);
            }
        }
        npc->state = 0x16;
    }
    npc->target = target;
    return target != 0;
}
