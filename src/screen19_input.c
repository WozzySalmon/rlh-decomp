/* screen19_input 0x16bf78: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Once HUD model 0x104's clip passes frame 3, starts the flash (hud_weapon_flash_set, on, step 7) of models
 * 0x104 to 0x109, once (screen19_flashed); pops the screen when the clip has stopped playing, else advances the models
 * (verified from the words, meaning inferred). */
#include "ingame_menu.h"
#include "hud.h"

OWN(0x40fce8, int screen19_flashed);   /* the flash was started (inferred) */

void screen19_input(void)
{
    int i;

    if (menu_model(0x104)->anim.frame >= 4 && screen19_flashed == 0) {
        screen19_flashed = 1;
        i = 0x104;
        do {
            hud_weapon_flash_set(i, 1, 7);
            i++;
        } while (i < 0x10a);
    }
    if (menu_model(0x104)->anim.playing == 0) {
        screen19_flashed = 0;
        screen_pop();
        return;
    }
    menu_models_update(0x104, 0x109);
}
