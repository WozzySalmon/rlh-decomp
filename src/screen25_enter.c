/* screen25_enter 0x178578: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts the clips of menu models 269 to 289 at mode 0 and sets each one's weapon flash off for 2 steps (verified
 * from the disassembly). */
#include "inventory_menu.h"
#include "hud.h"

void screen25_enter(void)
{
    int i;

    menu_models_start_clips(269, 289, 0);
    i = 269;
    do {
        hud_weapon_flash_set(i, 0, 2);
        i++;
    } while (i < 290);
}
