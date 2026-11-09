/* screen39_input 0x1747f0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The load list's input (screen 39) (inferred). If the memory card's status flags (card_get_status_flags_cached) differ
 * from the live ones (card_get_status_flags), pushes screen 62. Otherwise holds the game sub-mode at 2 in a level; D-pad
 * up (0x1000) and down (0x4000) move the cursor row and scroll the list (4 rows shown, count at 0x40fed0); 0x10 resumes
 * sound and pops; 0x40 starts the black tint if a fade is active and pushes screen 58 (verified from the disassembly). */
#include "ui_draw.h"
#include "hud.h"
#include "input.h"
#include "card_menu.h"

OWN(0x40fed0, int card_list_count);   /* how many entries the list holds (verified use; the writer is card_build_save_slot_list) */
/* black_tint is this file's own small data: the original reaches [0] gp-relative and [1..3] with a built
 * address (verified: the words match only with this definition; screen.h names the same address). */
OWN(0x40fc30, unsigned char black_tint[4]);

void screen39_input(void)
{
    unsigned int cached, now;

    card_get();
    cached = card_get_status_flags_cached(card_object, 0);
    card_get();
    now = card_get_status_flags(card_object, 0);
    if (cached != now) {
        screen_push_enter(62, 1);
        return;
    }
    if (game_state != 0)
        game_sub_mode = 2;
    if (pad_ports[0].word_108 & 0x1000) {
        menu_block.card_list.row = menu_block.card_list.row - 1;
        if (menu_block.card_list.row < 0) {
            if (menu_block.card_list.top > 0)
                menu_block.card_list.top = menu_block.card_list.top - 1;
            menu_block.card_list.row = menu_block.card_list.row + 1;
        }
        ui_sound_play(344);
    }
    if (pad_ports[0].word_108 & 0x4000) {
        unsigned char row = menu_block.card_list.row;

        menu_block.card_list.row = row + 1;
        if (menu_block.card_list.row >= card_list_count)
            menu_block.card_list.row = row;
        if (menu_block.card_list.row >= 4) {
            if (menu_block.card_list.top + menu_block.card_list.row < card_list_count)
                menu_block.card_list.top = menu_block.card_list.top + 1;
            menu_block.card_list.row = menu_block.card_list.row - 1;
        }
        ui_sound_play(344);
    }
    if (pad_ports[0].word_108 & 0x10) {
        sound_resume_all(1);
        screen_pop();
        ui_sound_play(346);
    }
    if (pad_ports[0].word_108 & 0x40) {
        if (fade_level())
            game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 0, black_tint[3], 1, 0);
        screen_push_enter(58, 1);
        ui_sound_play(346);
    }
}
