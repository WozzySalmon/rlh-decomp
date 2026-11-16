/* actor_delete_ent_message 0x100500: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Message handler of the actor-delete entity: message 0x29 (fire)
 * runs actor_delete_fire and returns 1; every other message goes to scriptent_use_message (verified). */
#include "scriptent.h"
#include "gameplay.h"

int actor_delete_ent_message(Actor *actor, int a1, int message, void *data, void *data2)
{
    if (message == 41) {
        actor_delete_fire(actor);
        return 1;
    }
    return scriptent_use_message(actor, a1, message, data, data2);
}
