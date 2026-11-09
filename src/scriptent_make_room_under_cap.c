/* scriptent_make_room_under_cap 0x1030a8: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 89 words, original 91; the end only: ours normalises the room test with `sltu v0,zero,v0` and leaves through one epilogue (`bne v0,zero,end; sltu`, then `sltu; ld ra; ld s0; jr`), the original returns 1 with `bne v0,zero,end; li v0,1` and ends its last test `beq v0,zero,end; ld ra; li v0,1; ld ra` — two epilogue entries, 2 words longer).
 * Before a spawn: walks the creature list (kind 7). While the live count (creature_spawned_count + spawn_list_length)
 * is above max(creature_cap - 4, 4), a spawned creature (the word at data +0x10, actor +0x178, is the spawner;
 * spawn_copy sets it) in a drawn or missing world section or in state 0xb8000001 goes into the far list, and
 * any other with +0xd0 (actor +0x238) zero is freed with its children. If the count still reaches creature_cap
 * the farthest four are freed. Returns 1 when there is room, 0 only if there is still none (verified: disassembly;
 * the roles are inferred). Its first argument to the far-list functions is the address of a 16-byte stack local that
 * they ignore (verified: they never read a0). */
#include "scriptent.h"
#include "world.h"

OWN(0x40f53c, int creature_spawned_count);   /* creature.h names it */
OWN(0x40f540, int spawn_list_length);        /* scriptent.h names it */

int scriptent_make_room_under_cap(void)
{
    char scratch[16];
    Actor *creature;
    char *data;
    int ok;

    scriptent_far_list_reset(scratch);
    for (creature = kind_lists[7].first; creature; creature = creature->next_of_kind) {
        if (!(creature_spawned_count + spawn_list_length > (creature_cap - 4 > 3 ? creature_cap - 4 : 4)))
            return 1;
        data = ACTOR_DATA(creature);
        if (*(int *)(data + 16)) {
            if (!(world_sections[*(int *)(data + 4)].flags & SECTION_DRAWN)
                && *(int *)(data + 4) != -1
                && ACTOR_FIELD(creature, int, 0x270) != 0xb8000001) {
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
    return 0;
}
