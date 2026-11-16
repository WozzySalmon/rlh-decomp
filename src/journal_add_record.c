/* journal_add_record 0x17a0f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the append
 * goes through prev->next (the original reloads it after each call instead of keeping a node local) and the kind's
 * extra value is a switch over 0, 1 and 2 (its compare tree splits at 2 and its bodies come out 1, 2, 0)).
 * Appends a node (tracked memory, layer 3) to a chapter's list: its value (value_base + 44), the title id, the
 * title's wrapped height for a box `rect[2]` wide, the kind and the kind's extra value (kind 0, 1 or 2); counts it
 * in the current game state's chapter (verified). */
#include "mem.h"
#include "strings.h"
#include "journal.h"
#include "text.h"


void journal_add_record(JournalNode **list, int kind, int value_base, int id, int kind1_extra, int kind2_extra, int kind0_extra, int *rect)
{
    JournalNode *node;
    JournalNode *prev;

    if (*list == 0) {
        mem_layer_push(3, 0);
        node = mem_alloc_tracked(0x1c);
        *list = node;
        mem_layer_pop(3);
        node->prev = 0;
    } else {
        prev = *list;
        while (prev->next != 0)
            prev = prev->next;
        mem_layer_push(3, 0);
        prev->next = mem_alloc_tracked(0x1c);
        mem_layer_pop(3);
        prev->next->prev = prev;
        node = prev->next;
    }
    node->value = value_base + 44;
    node->id = id;
    node->height = text_measure_height(string_lookup(journal_titles, id), rect[2]);
    node->kind = kind;
    switch (kind) {
    case 1:
        node->extra = kind1_extra;
        break;
    case 2:
        node->extra = kind2_extra;
        break;
    case 0:
        node->extra = kind0_extra;
        break;
    }
    node->next = 0;
    journal_view.counts[game_state_table[game_state].journal_chapter]++;
}
