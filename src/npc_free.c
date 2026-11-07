/* npc_free 0x131d08: clears the talk line's handle when this character is the one speaking it. */
#include "npc.h"

void npc_free(Actor *actor)
{
    if (actor == talk_line.speaker)
        talk_line.handle = 0;
}
