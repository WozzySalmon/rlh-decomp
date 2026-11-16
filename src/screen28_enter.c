/* screen28_enter 0x179ff0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts the clips of menu models 290 to 293 at mode 0 and sets model 290's weapon flash off for 5 steps (verified
 * from the disassembly). */
#include "screen.h"
#include "hud.h"
#include "ingame_menu.h"

void screen28_enter(void)
{
    menu_models_start_clips(290, 293, 0);
    hud_weapon_flash_set(290, 0, 5);
}
