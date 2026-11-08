/* journal_entry_view_draw 0x1795b8: draws the open journal entry's text in
 * the box x 175, y 60, 497 wide, 265 high, scrolled by the view's entry
 * offset; nothing while no entry is open (verified from the disassembly). */
#include "journal.h"

void journal_entry_view_draw(void)
{
    int rect[4] = { 175, 60, 497, 265 };

    if (journal_view.open_entry)
        journal_entry_draw(journal_view.open_entry, rect, journal_view.entry_scroll);
}
