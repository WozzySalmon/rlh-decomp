/* screen29_enter 0x17a058: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Like screen28_enter (clips of menu models 290 to 293 at mode 0, model 290's flash off for 5 steps), then starts
 * the screen tint with the black_tint colour (game_over_set_state; verified from the disassembly). */
#include "screen.h"
#include "hud.h"
#include "ingame_menu.h"

void screen29_enter(void)
{
    menu_models_start_clips(290, 293, 0);
    hud_weapon_flash_set(290, 0, 5);
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
}
