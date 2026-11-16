/* boss_find_ambush 0x107450: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the actor's
 * own words are read through a base at +0x168 (the original's addiu s1,s0,360 then lw 20(s1)) and both boss
 * globals are this file's own gp-relative data (OWN)).
 * Finds the first boss ambush point of type 4
 * among the actors of kind 0x38, resolves its path node (null when its
 * index is -1), and stores the node's group and the actor in the boss
 * globals (the group stays -1 when it has no node). Returns 1 if found,
 * else 0 (verified).
 * The original works from the actor's own words, past the Actor
 * (BossAmbushPoint's fields at +0x168 + 0x14 / 0x24 / 0x2c: addiu s1,s0,360
 * then lw 20(s1)), so they are read as offsets here (verified). */
#include "boss.h"
#include "actor_kind.h"

OWN(0x40f564, int boss_ambush_group);     /* boss.h names them; the original reaches both gp-relative */
OWN(0x40f568, Actor *boss_ambush_actor);

int boss_find_ambush(void)
{
    Actor *actor;
    char *data;

    boss_ambush_group = -1;
    boss_ambush_actor = 0;
    for (actor = kind_lists[KIND_BOSS_AMBUSH].first; actor; actor = actor->next_of_kind) {
        data = ACTOR_DATA(actor);             /* the actor's own words */
        if (*(int *)(data + 0x14) != 4)           /* type, +0x17c */
            continue;
        if (*(int *)(data + 0x24) != -1)          /* node_index, +0x18c */
            *(PathNode **)(data + 0x2c) = path_node_by_index(*(int *)(data + 0x24));
        else
            *(PathNode **)(data + 0x2c) = 0;      /* node, +0x194 */
        if (*(PathNode **)(data + 0x2c))
            boss_ambush_group = (*(PathNode **)(data + 0x2c))->group;
        boss_ambush_actor = actor;
        return 1;
    }
    return 0;
}
