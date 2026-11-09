/* screen39_input 0x1747f0: UNCHECKED (match_check.py: NO MATCH, 136 words differ, ours 134 words, original 139; the
 * card_object reads: the original reads it absolute (lui + lw) everywhere except one load in a branch-likely delay slot,
 * which it reads gp-relative, and game_state in a delay slot likewise; one name per address cannot give both forms, so
 * ours reads it gp-relative everywhere; and black_tint's first byte is gp-relative while the other three are absolute).
 * The load list's input (screen 39) (inferred). If the memory card's status flags (card_get_status_flags_cached) differ
 * from the live ones (card_get_status_flags), pushes screen 62. Otherwise holds the game sub-mode at 2 in a level; D-pad
 * up (0x1000) and down (0x4000) move the cursor row and scroll the list (4 rows shown, count at 0x40fed0); 0x10 resumes
 * sound and pops; 0x40 starts the black tint if a fade is active and pushes screen 58 (verified from the disassembly). */
#include "ui_draw.h"
#include "hud.h"
#include "input.h"
#include "card_menu.h"

OWN(0x40fed0, int card_list_count);   /* how many entries the list holds (verified use; the writer is card_build_save_slot_list) */
OWN(0x410258, CardObject *card_object);
OWN(0x410488, int game_state);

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
        card_list.row = card_list.row - 1;
        if (card_list.row < 0) {
            if (card_list.top > 0)
                card_list.top = card_list.top - 1;
            card_list.row = card_list.row + 1;
        }
        ui_sound_play(344);
    }
    if (pad_ports[0].word_108 & 0x4000) {
        unsigned char row = card_list.row;

        card_list.row = row + 1;
        if (card_list.row >= card_list_count)
            card_list.row = row;
        if (card_list.row >= 4) {
            if (card_list.top + card_list.row < card_list_count)
                card_list.top = card_list.top + 1;
            card_list.row = card_list.row - 1;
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
