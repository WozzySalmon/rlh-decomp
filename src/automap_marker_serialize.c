/* automap_marker_serialize 0x12ddb8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Saves or loads the marker's two state words at actor +0x17c and +0x180; returns the bytes used (verified). */
#include "gameplay.h"

int automap_marker_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_u32((char *)actor + 0x17c, buffer, mode);
    buffer += serialize_u32((char *)actor + 0x180, buffer, mode);
    return buffer - start;
}
