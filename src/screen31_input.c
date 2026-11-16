/* screen31_input 0x169238: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Advances menu models 295 to 319; when model 312's clip is no longer playing it pops the screen and clears
 * game_sub_mode (verified: disassembly). */
#include "screen.h"

void screen31_input(void)
{
    menu_models_update(295, 319);
    if (menu_model(312)->anim.playing == 0) {
        screen_pop();
        game_sub_mode = 0;
    }
}
