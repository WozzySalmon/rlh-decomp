/* creature_find_attack_target 0x1176a0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the link
 * is read through the +0x168 data block (`(*(CreatureLink **)(data + 0xe4))`, as creature_follow_path_target's
 * original), the range is 999.9f, and the type test is written constant-first (`25 == creature->type`) so the 25
 * loads before the type and fills the found test's delay slot).
 * Looks for a target (actor_find_target,
 * class 3, within the type record's angle and 999.9 units) when the type
 * record has a near or sight range, drops candidates its type may not
 * attack, and hands the result to creature_attack_target. 0 and no target
 * when the record has no range. */
#include "cone.h"
#include "creature.h"


int creature_find_attack_target(Creature *creature)
{
    ActorArmor *rec = creature->armor;
    char *data = (char *)&creature->template_model;   /* +0x168: the data block the type record is applied to; the link is its word at +0xe4 (as creature_follow_path_target's original) */
    Actor *found;

    if (rec->near_range == 0 && rec->far_range == 0) {
        creature->target = 0;
        return 0;
    }
    found = actor_find_target((Actor *)creature, 3, 0, ACTOR_FIELD((*(CreatureLink **)(data + 0xe4))->actor, int, 0x14), rec->view_angle, 999.9f);
    if (found) {
        if (25 == creature->type && found->type != 1 && found->type != 0xc)
            found = 0;
        if (found && !(found->flags2 & 0x40) && creature->type != 25)
            found = 0;
    }
    return creature_attack_target(creature, found);
}
