/* screen28_input 0x17a020: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Steps menu models 290 to 293 and pops the screen once model 290's clip has stopped (verified from the
 * disassembly). */
#include "inventory_menu.h"

void screen28_input(void)
{
    menu_models_update(290, 293);
    if (menu_model(290)->anim.playing == 0)
        screen_pop();
}
