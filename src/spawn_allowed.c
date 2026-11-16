/* spawn_allowed 0x1034a0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the flag is set
 * after the lookup call, not at its declaration).
 * Asks the actor named by the spawner's +0x1d8
 * (message 0x77, a flag preset to 1) whether spawning is allowed. Returns
 * the flag: 1 when there is no such actor or it leaves it set. */
#include "scriptent.h"

int spawn_allowed(Actor *spawner)
{
    int allowed;
    Actor *gate = actor_by_decl_index(SPAWNER(spawner)->allowed_decl);

    allowed = 1;
    if (gate)
        actor_send_message(gate, spawner, 0x77, (int)&allowed, 0);
    return allowed;
}
