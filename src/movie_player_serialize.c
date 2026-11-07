/* movie_player_serialize 0x1023b0: saves or loads the movie player's
 * field at actor +0x17c; returns the bytes used. */
#include "scriptent.h"

int movie_player_serialize(Actor *actor, int mode, char *buffer)
{
    return serialize_u32((char *)actor + 0x17c, buffer, mode);
}
