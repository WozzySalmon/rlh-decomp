/* player_enable_all_weapons 0x1407d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Level-load reset: clears the breathing settings and sets both enable flags of every weapon type's row
 * (verified). */
#include "player.h"
#include "level.h"

void player_enable_all_weapons(void)
{
    int i;

    player_clear_breathing();
    for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
        weapon_enabled[i].primary = 1;
        weapon_enabled[i].alternate = 1;
    }
}
