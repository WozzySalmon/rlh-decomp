/* screen41_input 0x175230: UNCHECKED (match_check.py: NO MATCH, 112 words differ, ours 110 words, original 116; the
 * card_object / game_state reads, as in screen39_input). The confirm prompt's input (screen 41) (inferred). A changed
 * card status pops the screen and pushes 62; D-pad left / right (0x8000 / 0x2000) flip the choice between 0 and 1 (sound
 * 344); 0x10 pops; 0x40 pops (choice 0), or pops, pushes screen 60 and then 59 (choice 1) (verified from the
 * disassembly). */
#include "ui_draw.h"
#include "hud.h"
#include "input.h"
#include "card_menu.h"

OWN(0x410258, CardObject *card_object);
OWN(0x410488, int game_state);

void screen41_input(void)
{
    unsigned int cached;

    card_get();
    cached = card_get_status_flags_cached(card_object, 0);
    card_get();
    if (cached != card_get_status_flags(card_object, 0)) {
        screen_pop();
        screen_push_enter(62, 1);
        return;
    }
    if (game_state != 0)
        game_sub_mode = 2;
    if (pad_ports[0].word_108 & 0x8000) {
        card_list.choice = card_list.choice - 1;
        if (card_list.choice < 0)
            card_list.choice = 1;
        ui_sound_play(344);
    }
    if (pad_ports[0].word_108 & 0x2000) {
        card_list.choice = card_list.choice + 1;
        if (card_list.choice >= 2)
            card_list.choice = 0;
        ui_sound_play(344);
    }
    if (pad_ports[0].word_108 & 0x10) {
        screen_pop();
        ui_sound_play(346);
    }
    if (pad_ports[0].word_108 & 0x40) {
        if (card_list.choice == 0)
            screen_pop();
        else {
            screen_pop();
            screen_push(60);
            screen_push_enter(59, 1);
        }
        ui_sound_play(346);
    }
}
