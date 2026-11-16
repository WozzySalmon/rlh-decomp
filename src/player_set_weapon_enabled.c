/* player_set_weapon_enabled 0x140818: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Script action PAT_DisableWeapon: sets the primary and alternate allowed flags of weapon type 0x11f..0x132; other
 * types are ignored (verified). */
#include "player.h"
#include "script_actions.h"

void player_set_weapon_enabled(int weapon, int a1, int a2)
{
    unsigned int index = weapon - 0x11f;

    if (index < WEAPON_TYPE_COUNT) {
        weapon_enabled[index].primary = a1;
        weapon_enabled[index].alternate = a2;
    }
}
