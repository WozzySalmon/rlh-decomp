/* screen65_input 0x16daa0: the New Game chapter choice: Up or Down toggles it,
 * Triangle backs out, Cross starts state 13 (choice 0) or 16 with the intro
 * movie flag (choice 1) with load mode 1 and the automap cleared (verified). */
#include "ingame_menu.h"
#include "path.h"
#include "level.h"
#include "save.h"

void screen65_input(void)
{
    if (pad_pressed & 0x5000) {
        menu_block.bytes[4] = (menu_block.bytes[4] == 0);
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x10) {
        screen_pop();
        ui_sound_play(0x15a);
    }
    if (pad_pressed & 0x40) {
        if (menu_block.bytes[4] == 0) {
            screen_pop();
            level_requested = 13;
            save_set_load_mode(1);
            automap_reset_cache();
        } else {
            screen_pop();
            level_opening_movie = 1;
            level_requested = 16;
            save_set_load_mode(1);
            automap_reset_cache();
        }
        screen_pop();
        ui_sound_play(0x15a);
    }
}
