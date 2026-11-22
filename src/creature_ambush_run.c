/* creature_ambush_run 0x11a798: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since its last
 * path returns creature_ambush_pose's result: the original's jal and return, where a void call ends in a tail
 * jump; the early-return paths as one block each, by Gemini 4 Neon).
 * A creature running to its ambush spot:
 * with no target it goes to CREATURE_STATE_IDLE; otherwise it follows its
 * route, drops route flag 0x20000000 and the route node, and on reaching the
 * end of the route runs to its move target, then idles and poses
 * (creature_ambush_pose). Route flag 0x40000000 sends it to
 * CREATURE_STATE_IDLE instead. */
#include "creature_update.h"
#include "path.h"

int creature_ambush_run(Creature *creature)
{
    Actor *self = (Actor *)creature;
    char *data = (char *)self + 0x168;
    Actor *target = ((Creature *)self)->target;

    if (target == 0) {
        ((Creature *)self)->state = 0xd;
        return;
    }
    *(Actor **)(data + 0xec) = target;
    if (!path_follow_step(self, 0))
        return;
    ((Creature *)self)->route_flags &= ~0x20000000u;
    ((Creature *)self)->route_node = 0;
    if (((Creature *)self)->route_flags & 0x40000000) {
        ((Creature *)self)->state = 0xd;
        return;
    }
    if (!path_step_run(self, (PathNode *)&((Creature *)self)->move_target, *(float *)(data + 0x68)))
        return;
    actor_start_idle(self);
    return creature_ambush_pose((Creature *)self, target);
}
