/* screen65_input 0x16daa0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the pad word is
 * read through the record (pad_ports[0].word_108, 8 bytes for the first test) and the toggle through a MenuBlock
 * pointer, giving the original's built bases and displacements, with level_opening_movie as this file's OWN).
 * The New Game chapter choice: Up or Down toggles it,
 * Triangle backs out, Cross starts state 13 (choice 0) or 16 with the intro
 * movie flag (choice 1) with load mode 1 and the automap cleared (verified). */
#include "ingame_menu.h"
#include "path.h"
#include "level.h"
#include "save.h"
#include "save_list.h"

/* This file's own gp-relative word (level.h's name; the original stores it with one gp-relative sw). */
OWN(0x40fd0c, int level_opening_movie);

void screen65_input(void)
{
    PadPort *pad = &pad_ports[0];

    if (*(long *)&pad->word_108 & 0x5000) {
        /* Through the record's pointer, as the original has it: the address built once (lui + addiu)
         * and the byte at displacement 4. The read is signed, so it is not the union's u_char view. */
        MenuBlock *m = &menu_block;
        *(signed char *)&m->bytes[4] = (*(signed char *)&m->bytes[4] == 0);
        ui_sound_play(0x158);
    }
    if (pad->word_108 & 0x10) {
        screen_pop();
        ui_sound_play(0x15a);
    }
    if (pad->word_108 & 0x40) {
        if (SAVE_LIST_ROW == 0) {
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
