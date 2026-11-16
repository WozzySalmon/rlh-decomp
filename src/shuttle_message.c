/* shuttle_message 0x141ad8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Ignores every message and returns 0 (verified). */
#include "shuttle.h"

int shuttle_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    return 0;
}
