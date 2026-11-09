/* scriptent_set_creature_cap 0x102bf0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Level load: sets the creature cap (0x40f548) to 10 on levels 0x39 and 0x16, 7 on level 0x2d and 18 on every other
 * level (verified: disassembly; the level is game_state, 0x410488). */
#include "scriptent.h"
#include "screen.h"

void scriptent_set_creature_cap(void)
{
    if (game_state == 0x39)
        creature_cap = 10;
    else if (game_state == 0x2d)
        creature_cap = 7;
    else if (game_state == 0x16)
        creature_cap = 10;
    else
        creature_cap = 18;
}
