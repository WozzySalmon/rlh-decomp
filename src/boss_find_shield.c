/* boss_find_shield 0x10c760: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Walks the actors of kind 0x39 (kind_lists[0x39]) and stores in boss_shield the last one whose declaration index
 * (the word at +0x17c) resolves, through actor_by_decl_index, to `boss`; 0 when none (verified: disassembly;
 * the kind's role is inferred). */
#include "creature_update.h"
#include "actor_kind.h"

OWN(0x40f5b8, Actor *boss_shield);

void boss_find_shield(Creature *creature)
{
    Actor *a;
    Actor *found;

    found = 0;
    for (a = kind_lists[KIND_SHIELD].first; a; a = a->next_of_kind)
        if (actor_by_decl_index(*(int *)((char *)a + 0x17c)) == (Actor *)creature)
            found = a;
    boss_shield = found;
}
