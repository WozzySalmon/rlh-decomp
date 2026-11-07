/* journal_list_input 0x179b38: the entry list's input. The right stick steps the selection one entry at once, then every 5 updates while held, keeping 10 rows in view; the list's pixel offset eases toward its target 20 an update; Cross opens a kind 0 entry; pad 0x4000 goes to the goals, 0x4 and 0x8 stay on the list (verified). */
#include "screen.h"
#include "journal.h"

void journal_list_input(void)
{
    JournalView *view = &journal_view;
    int step;
    int first;
    JournalNode *node;
    unsigned int pressed;

    if (journal_stick_y == 0 || journal_stick_frames == 5) {
        journal_stick_frames = 0;
        journal_stick_fresh = 1;
    }
    if (journal_stick_y != 0 && journal_stick_fresh == 0)
        journal_stick_frames = journal_stick_frames + 1;

    if (journal_stick_fresh != 0) {
        if (journal_stick_y < 0) {
            journal_stick_fresh = 0;
            node = view->current;
            if (node != 0 && node->prev != 0) {
                journal_set_current(node->prev, view->chapter);
                step = (unsigned short)(view->selected - 1);
                first = view->first_visible;
                view->selected = view->selected - 1;
                if (step < first)
                    view->first_visible = first - 1;
            }
        }
    }
    if (journal_stick_fresh != 0 && journal_stick_y > 0) {
        journal_stick_fresh = 0;
        node = view->current;
        if (node != 0 && node->next != 0) {
            journal_set_current(node->next, view->chapter);
            step = (unsigned short)(view->selected + 1);
            first = view->first_visible;
            view->selected = view->selected + 1;
            if (first + 9 < step)
                view->first_visible = first + 1;
        }
    }

    if (view->list_scroll != view->list_scroll_target) {
        if (view->list_scroll < view->list_scroll_target) {
            step = view->list_scroll + 20;
            if (!(step < view->list_scroll_target))
                step = view->list_scroll_target;
        } else {
            step = view->list_scroll - 20;
            if (!(view->list_scroll_target < step))
                step = view->list_scroll_target;
        }
        view->list_scroll = step;
    }

    pressed = pad_pressed;
    if (pressed & 0x40) {
        node = view->current;
        if (node != 0 && node->kind == 0) {
            view->substate = JOURNAL_ENTRY;
            view->entry_scroll = 0;
            view->open_entry = node->extra;
            view->entry_scroll_target = 0;
        }
    }
    pressed = pad_pressed;
    if (pressed & 0x4000)
        view->substate = JOURNAL_GOALS;
    if (pressed & 0x4)
        view->substate = JOURNAL_LIST;
    if (pressed & 0x8)
        view->substate = JOURNAL_LIST;
}
