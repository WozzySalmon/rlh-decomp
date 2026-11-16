/* screen24_input 0x178458: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Steps menu model animations
 * 269 to 289; once the model 289 clip has stopped, pops the screen after the update (verified from the disassembly). */
#include "inventory_menu.h"

void screen24_input(void)
{
    if (menu_model(289)->anim.playing == 0) {
        menu_models_update(269, 289);
        screen_pop();
    } else
        menu_models_update(269, 289);
}
