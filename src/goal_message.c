/* goal_message 0x101fc0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message handler of the goal entity: 0x29 fires it (returns 1); anything else is the common script entity's
 * (verified: disassembly). */
#include "scriptent.h"

int goal_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    if (message == 0x29) {
        goal_fire(actor);
        return 1;
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
