/* journal_entry_view_draw 0x1795b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * rect is filled by four int assignments, which the compiler stores as the original's four sw immediates (the
 * aggregate initialiser had been copied from .rodata with ldl/ldr)).
 * Draws the open journal entry's text in
 * the box x 175, y 60, 497 wide, 265 high, scrolled by the view's entry
 * offset; nothing while no entry is open (verified from the disassembly). */
#include "journal.h"

void journal_entry_view_draw(void)
{
    int rect[4];

    rect[0] = 175;
    rect[1] = 60;
    rect[2] = 497;
    rect[3] = 265;
    if (journal_view.open_entry)
        journal_entry_draw(journal_view.open_entry, rect, journal_view.entry_scroll);
}
