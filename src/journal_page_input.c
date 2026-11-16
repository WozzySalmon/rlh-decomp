/* journal_page_input 0x179e40: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since match_check
 * compares the code past its last return).
 * Runs the input of the journal's sub-page: the list (1), the open entry (2) or the goals (3) (verified). */
#include "journal.h"

void journal_page_input(void)
{
    switch (journal_view.substate) {
    case JOURNAL_LIST:
        journal_list_input();
        break;
    case JOURNAL_ENTRY:
        journal_scroll_step();
        break;
    case JOURNAL_GOALS:
        journal_goals_input();
        break;
    }
}
