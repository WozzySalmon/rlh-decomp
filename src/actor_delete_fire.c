/* actor_delete_fire 0x1004a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Fires an actor-delete script entity: sends message 0x12 (delete) to the
 * actor with the declaration index in its data (+0x1a0), with itself as the sender, sets its own state (+0x270)
 * to 2 (done), and logs "Deleting actor %d\n" (verified: disassembly). */
#include "scriptent.h"
#include "system.h"

void actor_delete_fire(Actor *actor)
{
    ActorDeleteData *d = (ActorDeleteData *)ACTOR_DATA(actor);

    ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)(actor_by_decl_index(d->target_decl), actor, 18, 0, 0);
    ACTOR_STATE(actor) = 2;
    debug_printf("Deleting actor %d\n", d->target_decl);
}
