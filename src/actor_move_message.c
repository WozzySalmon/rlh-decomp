/* actor_move_message 0x102238: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The actor mover's message handler: message
 * 0x29 (fire) moves its target; any other goes to the common "use" entity
 * handler. Returns 1 for 0x29. */
#include "scriptent.h"

int actor_move_message(Actor *actor, int sender, int message, void *data, void *data2)
{
    if (message == 0x29) {
        actor_move_fire(actor);
        return 1;
    }
    return scriptent_use_message(actor, sender, message, data, data2);
}
