/* journal_add_record 0x17a0f0: appends a node (tracked memory, layer 3) to a chapter's list: its value (value_base + 44), the title id, the title's wrapped height for a box `rect[2]` wide, the kind and the kind's extra value (kind 0, 1 or 2); counts it in the current game state's chapter (verified). */
#include "journal.h"

char *string_lookup(void *table, int id);              /* 0x1de578 */
int text_measure_height(char *text, unsigned short width);   /* 0x1b22b0 */
void *mem_alloc_tracked(int size);                     /* 0x1bb7c8 */
void mem_layer_push(int layer, int a1);                /* 0x1bc7f0 */
void mem_layer_pop(int layer);                         /* 0x1bc848 */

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
        node = mem_alloc_tracked(0x1c);
        prev->next = node;
        mem_layer_pop(3);
        node->prev = prev;
    }
    node->value = value_base + 44;
    node->id = id;
    node->height = text_measure_height(string_lookup(journal_titles, id), rect[2]);
    node->kind = kind;
    if (kind == 1)
        node->extra = kind1_extra;
    else if (kind == 0)
        node->extra = kind0_extra;
    else if (kind == 2)
        node->extra = kind2_extra;
    node->next = 0;
    journal_view.counts[game_state_table[game_state].journal_chapter]++;
}
