/* hud_weapon_flash 0x16a078: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The flash byte (+0x86, the first colour entry's current value) of a HUD object's menu model (verified). */
#include "hud.h"

int hud_weapon_flash(int index)
{
    return hud_object(index)->colours[0].current;
}
