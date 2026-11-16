/* movie_player_serialize 0x1023b0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * buffer pointer is advanced by the call's byte count and the function returns the distance from the start, as the
 * other serialize functions).
 * Saves or loads the movie player's
 * field at actor +0x17c; returns the bytes used. */
#include "scriptent.h"

int movie_player_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_u32((char *)actor + 0x17c, buffer, mode);
    return buffer - start;
}
