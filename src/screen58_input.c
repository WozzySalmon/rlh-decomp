/* screen58_input 0x175538: UNCHECKED (match_check.py: NO MATCH, 50 words differ, ours 138 words, original 138; the
 * card object is loaded into a2 before the saves where the original keeps it in s1 throughout, and one call's
 * argument moves are in another order; 2026-11-20: was a forced match, its three register pins and two empty asms
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: card_get_saved reloads card_object inside
 * its init block (the other path keeps s1), plus two nudges: an empty asm using card at the end keeps it in s1, a
 * memory barrier before card_find_dir_entry_index orders its argument moves a0 first.
 * Loads the selected save
 * (screen 58) (inferred): pauses sound, requests the level stored in the card object's table at +0xc0c for the selected
 * entry, copies the entry's directory name, and if the card finds it clears the load buffer (0x1f400 bytes) and calls
 * the card object's load entry (vtable +0x38); then sets the load mode (2 when the level differs from game_state, else
 * 3), loads the card settings, clears the sub-mode, resumes sound and pops to the game (verified from the disassembly). */
#include "card_menu.h"
#include "save.h"
#include "system.h"
#include "path.h"

/* card_get's body written out at its three uses, so that the created object is pinned to $17 (s1) where the match
 * needs it and the vtable to $3 (v1): the original keeps the new card object in s1 through all four expansions and loads the vtable into v1 and
 * the init entry into v0 (ours otherwise uses a2 for the object and v0/v1 for the vtable), and the pins write no
 * instruction (card_startup_check and screen62_input, both matches, need the $3 pin the same way). The header's own
 * inline does not give the $17 form. */
static __inline__ CardObject *card_get_saved(void)
{
    CardObject *card;

    if (!(card = card_object)) {
        CardVtable *vt;

        card = card_create();
        card_object = card;
        vt = card->vtable;
        vt->init.fn((char *)card + vt->init.adjust);
        card = card_object;
    }
    return card;
}

/* The same body where the caller then reads card_object itself: the original reads the object from the global after
 * the test (the second use takes it straight as a0, the first and fourth into a variable the level and the settings
 * call read), and a `card_get()` whose value is read keeps it in a register the original does not use. */
static __inline__ void card_get_now(void)
{
    if (!card_object) {
        CardVtable *vt;
        CardObject *card;

        card = card_create();
        card_object = card;
        vt = card->vtable;
        vt->init.fn((char *)card + vt->init.adjust);
    }
}

/* The vtable's load entry (CardVtable.load at +0x38): its arguments are the save's name, its size, the buffer
 * and 0 (inferred: the same form card_create_dir uses for +0x30 and +0x20). */
#define CARD_VENTRY_38(card) (&(card)->vtable->load)

void screen58_input(void)
{
    char name[32];
    int index;
    int level;
    CardObject *card;

    card_get_now();
    card = card_object;
    /* the 40-byte table of the card object that starts at +0xc0c; its first word is the level a save belongs to (inferred) */
    level = *(int *)((char *)card + 0xc0c + (menu_block.card_list.top + menu_block.card_list.row) * 40);
    sound_pause_all(1);
    level_request(level);
    card_get_now();
    strcpy(name, card_dir_entry_name(card_object, menu_block.card_list.top + menu_block.card_list.row, 0));
    index = 0;
    card = card_get_saved();
    if (card_find_dir_entry_index(card, name, &index, 0)) {
        memset(card_load_buffer, 0, 0x1f400);
        CARD_VENTRY_38(card)->fn((char *)card + CARD_VENTRY_38(card)->adjust, name, 0x1f400, card_load_buffer, 0);
    }
    save_set_load_mode(level == game_state ? 3 : 2);
    card_get_now();
    card = card_object;
    card_settings_load(card, menu_block.card_list.top + menu_block.card_list.row);
    game_sub_mode = 0;
    sound_resume_all(0);
    screen_pop_to_game();
}
