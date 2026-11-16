/* screen27_enter 0x179f88: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts the clip of menu model 290 at mode 1 and sets its weapon flash on for 12 steps (verified from the
 * disassembly). */
#include "screen.h"
#include "hud.h"
#include "ingame_menu.h"

void screen27_enter(void)
{
    menu_models_start_clips(290, 290, 1);
    hud_weapon_flash_set(290, 1, 12);
}
