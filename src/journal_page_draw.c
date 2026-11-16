/* journal_page_draw 0x179a20: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since match_check
 * compares the code past its last return).
 * Draws the journal page for the view's
 * sub-page: the entry list (1), the open entry (2) or the goal list (3)
 * (verified from the disassembly). */
#include "journal.h"

void journal_page_draw(void)
{
    switch (journal_view.substate) {
    case JOURNAL_LIST:
        journal_list_draw();
        break;
    case JOURNAL_ENTRY:
        journal_entry_view_draw();
        break;
    case JOURNAL_GOALS:
        goal_list_draw();
        break;
    }
}
