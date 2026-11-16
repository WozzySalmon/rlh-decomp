/* screen16_enter 0x179240: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts the screen tint with the black_tint colour for 10 steps (game_over_set_state) and starts the clip of menu
 * model 322 at mode 0 (verified from the disassembly). */
#include "screen.h"
#include "hud.h"
#include "ingame_menu.h"

void screen16_enter(void)
{
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
    menu_models_start_clips(322, 322, 0);
}
