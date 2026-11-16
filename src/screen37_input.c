/* screen37_input 0x17b498: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Updates the message box's opening clip (menu model 0x143); pops the screen once it has stopped playing. */
#include "screen.h"

void screen37_input(void)
{
    menu_models_update(0x143, 0x143);
    if (menu_model(0x143)->anim.playing == 0)
        screen_pop();
}
