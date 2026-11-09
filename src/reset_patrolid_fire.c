/* reset_patrolid_fire 0x102a48: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fires a reset-patrol-id entity: if the actor of declaration index data +0x38 exists and its health/patrol field
 * (actor +0x26c) is above zero, sends it message 0x2b carrying data +0x3c (verified: disassembly; roles inferred). */
#include "scriptent.h"

void reset_patrolid_fire(Actor *actor)
{
    ResetPatrolidData *d = (ResetPatrolidData *)ACTOR_DATA(actor);
    Actor *target = actor_by_decl_index(d->target_decl);

    if (target && ACTOR_HEALTH(target) > 0)
        actor_send_message(target, actor, 0x2b, d->patrol_id, 0);
}
