/* broken_door_message 0x1e83e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message handler of the broken-door actor: ignores every message and returns 0 (verified: disassembly). */
#include "broken_door.h"

int broken_door_message(Actor *actor, Actor *sender, int message, int arg1, void *arg2)
{
    return 0;
}
