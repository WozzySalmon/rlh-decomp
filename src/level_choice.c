/* level_choice 0x1b68e8: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since card.h's
 * CardInitEntry.fn returns a value, which gives the card's virtual call the original's registers).
 * Edits the front-end level file name of state 0
 * (the character 5 from the end of "lvl/Front_0?.psx") to '1', '2' or '3'
 * by how far the memory card's saves have progressed: progress 5-7 is '2',
 * 8-9 is '3', else '1' (verified from the compares). */
#include "state.h"
#include "card.h"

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
    progress = card_saved_progress(card_get());
    if ((unsigned int)(progress - 5) < 3)
        digit = '2';
    else if ((unsigned int)(progress - 8) <= 1)
        digit = '3';
    game_state_table[0].file_name[length - 5] = digit;
}
