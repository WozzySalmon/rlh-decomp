/* journal_list_input 0x179b38: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since opening an
 * entry's text is a macro of its own).
 * The entry list's input. The right stick steps the selection one entry at once, then every 5 updates while held,
 * keeping 10 rows in view; the list's pixel offset eases toward its target 20 an update; Cross opens a kind 0
 * entry; pad 0x4000 goes to the goals, 0x4 and 0x8 stay on the list (verified). */
#include "screen.h"
#include "journal.h"
#include "input.h"

OWN(0x40ffb4, int journal_stick_fresh);
OWN(0x40ffb8, int journal_stick_frames);

/* Shows an entry's text from its top. A macro in the original (inferred: its stores stay behind the load of the text's
 * number, which GCC keeps so only at a do { } while (0)'s edge). */
#define JOURNAL_SHOW_BODY(view, body) do { \
    (view)->entry_scroll = 0; \
    (view)->entry_scroll_target = 0; \
    journal_view.open_entry = (body); \
} while (0)

void journal_list_input(void)
{
    int first;
    unsigned int tmp;
    unsigned int ufirst;
    JournalNode *node;
    JournalNode *entry;
    unsigned int pressed;

    if (pad_ports[0].analog[1] == 0 || journal_stick_frames == 5) {
        journal_stick_frames = 0;
        journal_stick_fresh = 1;
    }
    if (pad_ports[0].analog[1] != 0 && journal_stick_fresh == 0)
        journal_stick_frames = journal_stick_frames + 1;

    if (journal_stick_fresh != 0) {
        if (pad_ports[0].analog[1] < 0) {
            journal_stick_fresh = 0;
            node = journal_view.current;
            if (node != 0 && node->prev != 0) {
                journal_set_current(node->prev, journal_view.chapter);
                tmp = (unsigned short)(journal_view.selected - 1);
                ufirst = journal_view.first_visible;
                journal_view.selected = journal_view.selected - 1;
                if (tmp < ufirst)
                    journal_view.first_visible = ufirst - 1;
            }
        }
    }
    if (journal_stick_fresh != 0 && pad_ports[0].analog[1] > 0) {
        journal_stick_fresh = 0;
        node = journal_view.current;
        if (node != 0 && node->next != 0) {
            journal_set_current(node->next, journal_view.chapter);
            first = journal_view.first_visible;
            journal_view.selected = journal_view.selected + 1;
            if (first + 9 < journal_view.selected)
                journal_view.first_visible = first + 1;
        }
    }

    if (journal_view.list_scroll != journal_view.list_scroll_target) {
        if (journal_view.list_scroll < journal_view.list_scroll_target) {
            journal_view.list_scroll = journal_view.list_scroll + 20 < journal_view.list_scroll_target ? journal_view.list_scroll + 20 : journal_view.list_scroll_target;
        } else {
            journal_view.list_scroll = journal_view.list_scroll_target < journal_view.list_scroll - 20 ? journal_view.list_scroll - 20 : journal_view.list_scroll_target;
        }
    }

    if (pad_ports[0].pressed & 0x40) {
        JournalView *view = &journal_view;
        unsigned int body;

        entry = journal_view.current;
        if (entry != 0 && entry->kind == 0) {
            journal_view.substate = JOURNAL_ENTRY;
            body = entry->extra;
            JOURNAL_SHOW_BODY(view, body);
        }
    }
    pressed = pad_ports[0].pressed;
    if (pressed & 0x4000)
        journal_view.substate = JOURNAL_GOALS;
    if (pressed & 0x4)
        journal_view.substate = JOURNAL_LIST;
    if (pressed & 0x8)
        journal_view.substate = JOURNAL_LIST;
}
