/* actor_spawn_level_declarations 0x18bd00: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it
 * is a plain for loop).
 * Makes an actor for each of the level's declarations (actor_decl_count of them in decl_table) whose flag bit 0 is
 * clear and which actor_declaration_excluded(5, its +0x3c word, 0, 1) does not exclude; stores it in decl_actors by
 * declaration index, numbers it (+0x2c) with the index and sets flag 0x800; returns how many it made (verified from
 * the disassembly). */
#include "actor_create.h"
#include "actor_update.h"
#include "level_data.h"
#include "path.h"
#include "spawner.h"

OWN(0x41014c, char *decl_table);   /* level_data.h names it */

int actor_spawn_level_declarations(void)
{
    int spawned = 0;
    ActorDeclaration *declaration = (ActorDeclaration *)decl_table;
    unsigned int i;

    for (i = 0; i < actor_decl_count; i++, declaration++) {
        if (!(declaration->flags & 1) && !actor_declaration_excluded(5, declaration->exclusion, 0, 1)) {
            Actor *actor = ((Actor *(*)(char *))actor_spawn_from_record)((char *)declaration);

            decl_actors[i] = actor;
            actor->field_2c = i;
            actor->flags |= 0x800;
            spawned++;
        }
    }
    return spawned;
}
