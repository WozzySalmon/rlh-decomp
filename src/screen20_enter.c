/* screen20_enter 0x16c098: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Sets the flash of HUD models 0x104 to 0x109 off (hud_weapon_flash_set with a step of 5) and starts their clips
 * at speed 0 (verified from the words, meaning inferred). */
#include "ingame_menu.h"
#include "hud.h"

void screen20_enter(void)
{
    int i;

    i = 0x104;
    do {
        hud_weapon_flash_set(i, 0, 5);
        i++;
    } while (i < 0x10a);
    menu_models_start_clips(0x104, 0x109, 0);
}
