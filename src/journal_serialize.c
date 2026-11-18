/* journal_serialize 0x17a498: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * JournalNode scratch record and a pointer-typed substate store through one JournalView base give sched2 the
 * original's address-pair order).
 * Saves or loads the journal: the view's words, the ten chapters' entry counts, each
 * entry (kind, value, title id, extra three times) and the 30 goal words. A load re-adds the entries with
 * journal_add_entry, then selects the current state's chapter (verified). */
#include "journal.h"
#include "save.h"

int journal_serialize(char *buffer, int mode)
{
    unsigned short counts[10];
    JournalNode entry;
    int tmp;
    char *start = buffer;
    int load = mode & 2;
    unsigned int i;
    JournalNode *node;
    int chapter;

    for (i = 0; i < 10; i++)
        counts[i] = 0;
    buffer += serialize_u32(&journal_view, buffer, mode);
    buffer += serialize_u32(&journal_view.unknown_14, buffer, mode);
    buffer += serialize_u32(&journal_view.unknown_18, buffer, mode);
    buffer += serialize_u32(&journal_view.open_entry, buffer, mode);
    buffer += serialize_u32(&journal_view.active, buffer, mode);
    buffer += serialize_u32(&journal_view.unknown_bc, buffer, mode);
    for (i = 0; i < 10; i++) {
        if (load) {
            buffer += serialize_u32(&tmp, buffer, mode);
            counts[i] = tmp;
        } else {
            counts[i] = journal_view.counts[i];
            tmp = journal_view.counts[i];
            buffer += serialize_u32(&tmp, buffer, mode);
        }
    }
    for (i = 0; i < 10; i++) {
        if (load) {
            if (counts[i] != 0) {
                do {
                    buffer += serialize_u32(&entry.kind, buffer, mode);
                    buffer += serialize_u32(&entry.value, buffer, mode);
                    buffer += serialize_u32(&entry.id, buffer, mode);
                    buffer += serialize_u32(&entry.extra, buffer, mode);
                    buffer += serialize_u32(&entry.extra, buffer, mode);
                    buffer += serialize_u32(&entry.extra, buffer, mode);
                    journal_add_entry(entry.kind, entry.value - 44, entry.id, entry.extra, entry.extra, entry.extra);
                } while (--counts[i] != 0);
            }
        } else {
            node = journal_view.lists[i];
            if (counts[i] != 0) {
                do {
                    buffer += serialize_u32(&node->kind, buffer, mode);
                    buffer += serialize_u32(&node->value, buffer, mode);
                    buffer += serialize_u32(&node->id, buffer, mode);
                    buffer += serialize_u32(&node->extra, buffer, mode);
                    buffer += serialize_u32(&node->extra, buffer, mode);
                    buffer += serialize_u32(&node->extra, buffer, mode);
                    node = node->next;
                } while (--counts[i] != 0);
            }
        }
    }
    if (load) {
        JournalView *view = &journal_view;
        /* A pointer-typed store gives the substate write its own alias set, so the chapter load does not
         * order it and sched2 emits the original's two address pairs. */
        *(void **)&view->substate = (void *)JOURNAL_LIST;
        chapter = game_state_table[game_state].journal_chapter;
        journal_set_current(view->lists[chapter], chapter);
    }
    for (i = 0; i < 30; i++)
        buffer += serialize_u32(&journal_goals[i], buffer, mode);
    return buffer - start;
}
