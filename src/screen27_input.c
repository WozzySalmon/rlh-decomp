/* screen27_input 0x179fb8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Steps menu model 290 and pops the screen once its clip has stopped (verified from the disassembly). */
#include "inventory_menu.h"

void screen27_input(void)
{
    menu_models_update(290, 290);
    if (menu_model(290)->anim.playing == 0)
        screen_pop();
}
