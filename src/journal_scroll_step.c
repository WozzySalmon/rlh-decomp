/* journal_scroll_step 0x179a78: the open entry's input: eases its scroll toward the target 40 pixels an update; pad bits 0x10, 0x40, 0x4 and 0x8 return to the entry list, 0x4000 goes to the goals (verified). */
#include "screen.h"
#include "journal.h"

void journal_scroll_step(void)
{
    JournalView *view = &journal_view;
    int step;
    unsigned int pressed;

    if (view->entry_scroll != view->entry_scroll_target) {
        if (view->entry_scroll < view->entry_scroll_target) {
            step = view->entry_scroll + 40;
            if (!(step < view->entry_scroll_target))
                step = view->entry_scroll_target;
        } else {
            step = view->entry_scroll - 40;
            if (!(view->entry_scroll_target < step))
                step = view->entry_scroll_target;
        }
        view->entry_scroll = step;
    }
    pressed = pad_pressed;
    if (pressed & 0x10)
        view->substate = JOURNAL_LIST;
    if (pressed & 0x40)
        view->substate = JOURNAL_LIST;
    if (pressed & 0x4000)
        view->substate = JOURNAL_GOALS;
    if (pressed & 0x4)
        view->substate = JOURNAL_LIST;
    if (pressed & 0x8)
        view->substate = JOURNAL_LIST;
}
