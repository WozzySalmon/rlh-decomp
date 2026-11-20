/* actor_spawn_level_declarations 0x18bd00: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 48 words,
 * original 48; the spawn count and the declaration pointer swap registers (ours s3 and s2, the original s2 and
 * s3), which also swaps the two saves; 2026-11-20: was a forced match, its register pin dropped by the owner's
 * rule of 2026-11-19).
 * Makes an actor for each of the level's declarations (actor_decl_count of them in decl_table) whose flag bit 0
 * is clear and which actor_declaration_excluded(5, its +0x3c word, 0, 1) does not exclude; stores it in
 * decl_actors by declaration index, numbers it (+0x2c) with the index and sets flag 0x800; returns how many it
 * made (verified from the disassembly).
 * The made-count is the register s2 as the original has it (`register ... asm`; the allocator otherwise gives it
 * s3). actor_spawn_from_record's void prototype (spawner.h) is cast away to read its result. */
#include "actor_create.h"
#include "actor_update.h"
#include "level_data.h"
#include "path.h"
#include "spawner.h"

OWN(0x41014c, char *decl_table);   /* level_data.h names it */

int actor_spawn_level_declarations(void)
{
    int spawned;
    ActorDeclaration *declaration;
    unsigned int i;
    Actor *actor;

    i = 0;
    spawned = 0;
    declaration = (ActorDeclaration *)decl_table;
    if (actor_decl_count != 0) {
        do {
            if (!(declaration->flags & 1) && !actor_declaration_excluded(5, declaration->exclusion, 0, 1)) {
                actor = ((Actor *(*)(char *))actor_spawn_from_record)((char *)declaration);
                spawned++;
                actor->field_2c = i;
                actor->flags |= 0x800;
                decl_actors[i] = actor;
            }
            i++;
            declaration++;
        } while (i < actor_decl_count);
    }
    return spawned;
}
