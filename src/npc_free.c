/* npc_free 0x131d08: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the talk line's lip levels when this character is the one speaking it. */
#include "npc.h"

void npc_free(Actor *actor)
{
    if (actor == talk_line.speaker)
        talk_line.levels = 0;
}
