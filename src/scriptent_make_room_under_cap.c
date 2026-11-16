/* scriptent_make_room_under_cap 0x1030a8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since
 * the change decomp-permuter found (its comment in the code)).
 * Before a spawn: walks the creature list (kind 7). While the live count (creature_spawned_count + spawn_list_length)
 * is above max(creature_cap - 4, 4), a spawned creature (the word at data +0x10, actor +0x178, is the spawner;
 * spawn_copy sets it) in a drawn or missing world section or in CREATURE_STATE_JUMP goes into the far list, and
 * any other with +0xd0 (actor +0x238) zero is freed with its children. If the count still reaches creature_cap
 * the farthest four are freed. Returns 1 when there is room, 0 only if there is still none (verified: disassembly;
 * the roles are inferred). Its first argument to the far-list functions is the address of a 16-byte stack local that
 * they ignore (verified: they never read a0). */
#include "scriptent.h"
#include "actor_kind.h"
#include "world.h"
#include "creature.h"   /* CREATURE_STATE_JUMP */

OWN(0x40f53c, int creature_spawned_count);   /* creature.h names it */
OWN(0x40f540, int spawn_list_length);        /* scriptent.h names it */

int scriptent_make_room_under_cap(void)
{
    char scratch[16];
    Actor *creature;
    char *data;
    char ok;   /* a char: as an int the test is normalised again before the return (decomp-permuter, 2026-11-10) */

    scriptent_far_list_reset(scratch);
    for (creature = kind_lists[KIND_CREATURE].first; creature; creature = creature->next_of_kind) {
        if (!(creature_spawned_count + spawn_list_length > (creature_cap - 4 > 3 ? creature_cap - 4 : 4)))
            return 1;
        data = ACTOR_DATA(creature);
        if (*(int *)(data + 16)) {
            if (!(world_sections[*(int *)(data + 4)].flags & SECTION_DRAWN)
                && *(int *)(data + 4) != -1
                && ACTOR_FIELD(creature, int, 0x270) != CREATURE_STATE_JUMP) {
                if (!*(int *)(data + 208)) {
                    scriptent_free_children(creature);
                    actor_free(creature);
                    creature_spawned_count--;
                }
            } else {
                scriptent_far_list_insert(scratch, creature);
            }
        }
    }
    ok = creature_spawned_count + spawn_list_length < creature_cap;
    if (!ok) {
        scriptent_free_farthest(scratch);
        ok = creature_spawned_count + spawn_list_length < creature_cap;
    }
    if (ok)
        return 1;
    /* no return here: the original falls off the end with v0 still holding ok, which is 0 */
}
