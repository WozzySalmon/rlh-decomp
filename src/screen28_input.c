/* screen28_input 0x17a020: Steps menu models 290 to 293 and pops the screen once model 290's clip has stopped
 * (verified from the disassembly). */
#include "inventory_menu.h"

void screen28_input(void)
{
    menu_models_update(290, 293);
    if (menu_model(290)->anim.playing == 0)
        screen_pop();
}
