/* screen20_input 0x16c010: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Pops the screen once HUD model 0x104's clip has stopped playing; until then advances models 0x104 to 0x109
 * (verified from the words, meaning inferred). */
#include "ingame_menu.h"

void screen20_input(void)
{
    if (menu_model(0x104)->anim.playing == 0) {
        screen_pop();
        return;
    }
    menu_models_update(0x104, 0x109);
}
