/* screen25_input 0x1784a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Pops the screen once menu
 * model 289's clip has stopped, otherwise steps the animations of menu models 269 to 289 (verified from the
 * disassembly). */
#include "inventory_menu.h"

void screen25_input(void)
{
    if (menu_model(289)->anim.playing == 0)
        screen_pop();
    else
        menu_models_update(269, 289);
}
