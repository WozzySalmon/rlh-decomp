/* screen26_input 0x1784d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Pops the whole stack to the game once menu model 289's clip has stopped, else steps the animations of models 260
 * to 268, then 269 to 289 (verified from the disassembly). */
#include "inventory_menu.h"

void screen26_input(void)
{
    if (menu_model(289)->anim.playing == 0)
        screen_pop_to_game();
    else {
        menu_models_update(260, 268);
        menu_models_update(269, 289);
    }
}
