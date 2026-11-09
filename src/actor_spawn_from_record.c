/* actor_spawn_from_record 0x18bcb0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Makes the actor an ActorDeclaration describes (verified from the disassembly): builds a matrix from the
 * record's quaternion, then calls actor_create with the record's kind, type 0, its position and data, owner 0.
 * The original returns the actor (its caller actor_spawn_level_declarations uses it); the header's prototype
 * says void, which is left alone. */
#include "spawner.h"
#include "actor_create.h"
#include "level_data.h"
#include "maths.h"

void actor_spawn_from_record(char *record)
{
    ActorDeclaration *declaration;
    RwMatrix matrix;

    declaration = (ActorDeclaration *)record;
    quat_to_matrix(&matrix, declaration->rotation);
    actor_create(declaration->kind, 0, &declaration->position, &matrix, declaration->data, 0, 0);
}
