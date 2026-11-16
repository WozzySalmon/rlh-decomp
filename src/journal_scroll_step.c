/* journal_scroll_step 0x179a78: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the arms read the
 * target into `to` and one `if (closer) to = step;` after them gives the original's single movn at their merge; a
 * `view` local for the scroll block with direct journal_view.substate stores after it gives the original's a2 high
 * part and a1 address, rebuilt per store).
 * The open entry's input: eases its scroll toward the target 40 pixels an update; pad bits 0x10, 0x40, 0x4 and 0x8 return to the entry list, 0x4000 goes to the goals (verified).
 * The scroll block reads `to` (the target) in both arms and picks the step
 * with one `if (closer) to = step;` after them: that is the original's one
 * if-converted movn at the merge of the two arms, reached from both. */
#include "screen.h"
#include "journal.h"

void journal_scroll_step(void)
{
    JournalView *view = &journal_view;
    int closer, step, to;
    unsigned int pressed;

    if (view->entry_scroll != view->entry_scroll_target) {
        if (view->entry_scroll < view->entry_scroll_target) {
            step = view->entry_scroll + 40;
            to = view->entry_scroll_target;
            closer = step < to;
        } else {
            step = view->entry_scroll - 40;
            to = view->entry_scroll_target;
            closer = to < step;
        }
        if (closer)
            to = step;
        view->entry_scroll = to;
    }
    pressed = pad_pressed;
    if (pressed & 0x10)
        journal_view.substate = JOURNAL_LIST;
    if (pressed & 0x40)
        journal_view.substate = JOURNAL_LIST;
    if (pressed & 0x4000)
        journal_view.substate = JOURNAL_GOALS;
    if (pressed & 0x4)
        journal_view.substate = JOURNAL_LIST;
    if (pressed & 0x8)
        journal_view.substate = JOURNAL_LIST;
}
