/* boss_find_ambush 0x107450: finds the first boss ambush point of type 4
 * among the actors of kind 0x38, resolves its path node (null when its
 * index is -1), and stores the node's group and the actor in the boss
 * globals (the group stays -1 when it has no node). Returns 1 if found,
 * else 0 (verified). */
#include "boss.h"

int boss_find_ambush(void)
{
    BossAmbushPoint *point;

    boss_ambush_group = -1;
    boss_ambush_actor = 0;
    for (point = (BossAmbushPoint *)kind_lists[KIND_BOSS_AMBUSH].first; point;
         point = (BossAmbushPoint *)point->actor.next_of_kind) {
        if (point->type != 4)
            continue;
        if (point->node_index == -1)
            point->node = 0;
        else
            point->node = path_node_by_index(point->node_index);
        if (point->node)
            boss_ambush_group = point->node->group;
        boss_ambush_actor = &point->actor;
        return 1;
    }
    return 0;
}
