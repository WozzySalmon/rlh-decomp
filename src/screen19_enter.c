/* screen19_enter 0x16c048: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Makes HUD models 0x104 to 0x109 fully transparent (menu_model_alpha_fade with fade 0 and alpha 255; the port's
 * notes say alpha 0) and starts their clips at speed 1 (verified from the words, meaning inferred). */
#include "ingame_menu.h"

void screen19_enter(void)
{
    int i;

    i = 0x104;
    do {
        menu_model_alpha_fade(i, 0, 255);
        i++;
    } while (i < 0x10a);
    menu_models_start_clips(0x104, 0x109, 1);
}
