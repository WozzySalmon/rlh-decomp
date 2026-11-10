/* prop_serialize 0x12d278: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves or loads a prop through the generic actor
 * serializer only (verified). */
#include "gameplay.h"

int prop_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_actor_base(actor, buffer, mode);
    return buffer - start;
}
