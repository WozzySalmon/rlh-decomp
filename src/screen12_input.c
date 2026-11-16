/* screen12_input 0x179e98: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The journal screen's input: sub-page 1 runs the list input, 2 the scroll step; then Start (pad bit 0x100) pushes
 * screen 29 with sound paused (a1 = 1) (verified from the disassembly). */
#include "journal.h"
#include "screen.h"

void screen12_input(void)
{
    switch (journal_view.substate) {
    case JOURNAL_LIST:
        journal_list_input();
        break;
    case JOURNAL_ENTRY:
        journal_scroll_step();
        break;
    }
    if (pad_pressed & 0x100)
        screen_push_enter(29, 1);
}
