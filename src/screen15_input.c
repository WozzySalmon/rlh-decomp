/* screen15_input 0x179180: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Updates the receipt's opening clip (menu model 0x142); pops the screen once it has stopped playing (verified).
 */
#include "screen.h"

void screen15_input(void)
{
    menu_models_update(0x142, 0x142);
    if (menu_model(0x142)->anim.playing == 0)
        screen_pop();
}
