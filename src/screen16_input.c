/* screen16_input 0x179208: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Steps menu model 322 and pops the screen once its clip has stopped (verified from the disassembly). */
#include "inventory_menu.h"

void screen16_input(void)
{
    menu_models_update(322, 322);
    if (menu_model(322)->anim.playing == 0)
        screen_pop();
}
