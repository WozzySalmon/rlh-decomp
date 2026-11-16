/* journal_serialize 0x17a498: saves or loads the journal: the view's words, the ten chapters' entry counts, each
 * entry (kind, value, title id, extra three times) and the 30 goal words. A load re-adds the entries with
 * journal_add_entry, then selects the current state's chapter (verified). */
#include "journal.h"
#include "save.h"

int journal_serialize(char *buffer, int mode)
{
    unsigned short counts[10];
    int tmp;
    int kind, value, id, extra;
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
    buffer += serialize_u32(&journal_view.unknown_b8, buffer, mode);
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
                    buffer += serialize_u32(&kind, buffer, mode);
                    buffer += serialize_u32(&value, buffer, mode);
                    buffer += serialize_u32(&id, buffer, mode);
                    buffer += serialize_u32(&extra, buffer, mode);
                    buffer += serialize_u32(&extra, buffer, mode);
                    buffer += serialize_u32(&extra, buffer, mode);
                    journal_add_entry(kind, value - 44, id, extra, extra, extra);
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
        journal_view.substate = JOURNAL_LIST;
        chapter = game_state_table[game_state].journal_chapter;
        journal_set_current(journal_view.lists[chapter], chapter);
    }
    for (i = 0; i < 30; i++)
        buffer += serialize_u32(&journal_goals[i], buffer, mode);
    return buffer - start;
}
