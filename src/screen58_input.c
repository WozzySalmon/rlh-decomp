/* screen58_input 0x175538: UNCHECKED (match_check.py: NO MATCH, 144 words differ, ours 145 words, original 138; the
 * original keeps the card pointer of each inlined card_get in s1 and ours copies it from a1). Loads the selected save
 * (screen 58) (inferred): pauses sound, requests the level stored in the card object's table at +0xc0c for the selected
 * entry, copies the entry's directory name, and if the card finds it clears the load buffer (0x1f400 bytes) and calls
 * the card object's load entry (vtable +0x38); then sets the load mode (2 when the level differs from game_state, else
 * 3), loads the card settings, clears the sub-mode, resumes sound and pops to the game (verified from the disassembly). */
#include "card_menu.h"
#include "save.h"
#include "system.h"
#include "path.h"

void screen58_input(void)
{
    char name[32];
    int index;
    int level;
    CardObject *card;

    card = card_get();
    sound_pause_all(1);
    /* the 40-byte table of the card object that starts at +0xc0c; its first word is the level a save belongs to (inferred) */
    level = *(int *)((char *)card + 0xc0c + (menu_block.card_list.top + menu_block.card_list.row) * 40);
    level_request(level);
    card_get();
    strcpy(name, card_dir_entry_name(card_object, menu_block.card_list.top + menu_block.card_list.row, 0));
    index = 0;
    card = card_get();
    if (card_find_dir_entry_index(card, name, &index, 0)) {
        CardSaveEntry *load = (CardSaveEntry *)((char *)card->vtable + 0x38);

        memset(card_load_buffer, 0, 0x1f400);
        load->fn((char *)card + load->adjust, name, 0x1f400, card_load_buffer, 0);
    }
    save_set_load_mode(level != game_state ? 2 : 3);
    card = card_get();
    card_settings_load(card, menu_block.card_list.top + menu_block.card_list.row);
    game_sub_mode = 0;
    sound_resume_all(0);
    screen_pop_to_game();
}
