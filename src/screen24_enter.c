/* screen24_enter 0x178520: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts the clips of menu models 269 to 289 at mode 1 and sets each one's weapon flash on for 12 steps (verified
 * from the disassembly). */
#include "inventory_menu.h"
#include "hud.h"

void screen24_enter(void)
{
    int i;

    menu_models_start_clips(269, 289, 1);
    i = 269;
    do {
        hud_weapon_flash_set(i, 1, 12);
        i++;
    } while (i < 290);
}
