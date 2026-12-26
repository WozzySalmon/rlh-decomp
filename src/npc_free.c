/* npc_free 0x131d08: Clears the talk line's lip levels when this character is the one speaking it. */
#include "npc.h"

void npc_free(Actor *actor)
{
    if (actor == talk_line.speaker)
        talk_line.levels = 0;
}
