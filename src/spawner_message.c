/* spawner_message 0x12d8a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message handler for spawner actors: ignores everything and returns 0 (verified). */
#include "spawner.h"

int spawner_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    return 0;
}
