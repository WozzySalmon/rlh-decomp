/* journal_set_current 0x179298: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Makes `node` the journal's open chapter's selected entry, and the chapter's remembered one. */
#include "journal.h"

void journal_set_current(JournalNode *node, int chapter)
{
    journal_view.chapter = chapter;
    journal_view.current = node;
    journal_view.current_by_chapter[chapter] = node;
}
