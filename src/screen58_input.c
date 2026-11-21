/* screen58_input 0x175538: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the last
 * card_object reload is inside the lazy creation block, so only that path reloads and card stays in s1).
 * Loads the selected save
 * (screen 58) (inferred): pauses sound, requests the level stored in the card object's table at +0xc0c for the selected
 * entry, copies the entry's directory name, and if the card finds it clears the load buffer (0x1f400 bytes) and calls
 * the card object's load entry (vtable +0x38); then sets the load mode (2 when the level differs from game_state, else
 * 3), loads the card settings, clears the sub-mode, resumes sound and pops to the game (verified from the disassembly).
 * The card object's lazy creation is written out at each of the four uses: one function-wide variable holds the
 * object, as the original does. The third use reads the global into that variable; the fourth reads it inside its
 * own creation block, so the other path keeps the s1 value from the test. No pins or asms are used. */
#include "card_menu.h"
#include "save.h"
#include "system.h"
#include "path.h"

/* The vtable's load entry (CardVtable.load at +0x38): its arguments are the save's name, its size, the buffer
 * and 0 (inferred: the same form card_create_dir uses for +0x30 and +0x20). */
#define CARD_VENTRY_38(card) (&(card)->vtable->load)

void screen58_input(void)
{
    char name[32];
    int index;
    int level;
    CardObject *card;

    card = card_object;
    if (!card) {
        CardVtable *vt;

        card = card_create();
        card_object = card;
        vt = card->vtable;
        vt->init.fn((char *)card + vt->init.adjust);
        card = card_object;
    }
    level = *(int *)((char *)card + 0xc0c + (menu_block.card_list.top + menu_block.card_list.row) * 40);
    sound_pause_all(1);
    level_request(level);
    if (!card_object) {
        CardVtable *vt;

        card = card_create();
        card_object = card;
        vt = card->vtable;
        vt->init.fn((char *)card + vt->init.adjust);
    }
    strcpy(name, card_dir_entry_name(card_object, menu_block.card_list.top + menu_block.card_list.row, 0));
    index = 0;
    card = card_object;
    if (!card) {
        CardVtable *vt;

        card = card_create();
        card_object = card;
        vt = card->vtable;
        vt->init.fn((char *)card + vt->init.adjust);
        card = card_object;
    }
    if (card_find_dir_entry_index(card, name, &index, 0)) {
        memset(card_load_buffer, 0, 0x1f400);
        CARD_VENTRY_38(card)->fn((char *)card + CARD_VENTRY_38(card)->adjust, name, 0x1f400, card_load_buffer, 0);
    }
    save_set_load_mode(level == game_state ? 3 : 2);
    card = card_object;
    if (!card) {
        CardVtable *vt;

        card = card_create();
        card_object = card;
        vt = card->vtable;
        vt->init.fn((char *)card + vt->init.adjust);
        card = card_object;
    }
    card_settings_load(card, menu_block.card_list.top + menu_block.card_list.row);
    game_sub_mode = 0;
    sound_resume_all(0);
    screen_pop_to_game();
}
