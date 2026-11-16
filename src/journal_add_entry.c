/* journal_add_entry 0x17a2d8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Adds an entry to the current game state's chapter list (title box 245, 90, 420 by 220); if no entry was selected
 * yet, selects the chapter's first (verified). */
#include "journal.h"

void journal_add_entry(int kind, int value, int id, int kind1_extra, int kind2_extra, int kind0_extra)
{
    int rect[4];

    rect[0] = 245;
    rect[1] = 90;
    rect[2] = 420;
    rect[3] = 220;
    journal_add_record(&journal_view.lists[game_state_table[game_state].journal_chapter], kind, value, id, kind1_extra, kind2_extra, kind0_extra, rect);
    if (journal_view.current == 0)
        journal_set_current(journal_view.lists[game_state_table[game_state].journal_chapter], game_state_table[game_state].journal_chapter);
}
