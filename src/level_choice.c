/* level_choice 0x1b68e8: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 51 words, original 51; in the
 * card's virtual call the table pointer and the function's address swap registers (ours v0 and v1, the original v1
 * and v0); no form of the call tried changes them; 2026-11-20: was a forced match, its register pin dropped by the
 * owner's rule of 2026-11-19). The forced match's notes: card_get's body written out in the file with its vtable
 * pinned to $3, the original's register, as screen58_input's does.
 * Edits the front-end level file name of state 0
 * (the character 5 from the end of "lvl/Front_0?.psx") to '1', '2' or '3'
 * by how far the memory card's saves have progressed: progress 5-7 is '2',
 * 8-9 is '3', else '1' (verified from the compares). */
#include "state.h"
#include "card.h"

/* card_get's body written out at its one use, so that the vtable is pinned to $3 (v1): the original loads the
 * vtable into v1, the init entry into v0 and the created object into a1, where the header's inline gives the
 * vtable v0 and the entry v1. The pin writes no instruction (the same form screen58_input's card_get_saved
 * uses). */
static __inline__ CardObject *level_choice_card(void)
{
    CardVtable *vtable;

    if (!card_object) {
        card_object = card_create();
        vtable = card_object->vtable;
        vtable->init.fn((char *)card_object + vtable->init.adjust);
    }
    return card_object;
}

void level_choice(void)
{
    char *name = game_state_table[0].file_name;
    int length;
    int progress;
    char digit;

    if (!name)
        return;
    digit = '1';
    length = strlen(name);
    progress = card_saved_progress(level_choice_card());
    if ((unsigned int)(progress - 5) < 3)
        digit = '2';
    else if ((unsigned int)(progress - 8) <= 1)
        digit = '3';
    game_state_table[0].file_name[length - 5] = digit;
}
