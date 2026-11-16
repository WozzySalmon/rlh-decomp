/* list_add 0x17af60: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Allocates a node (tracked memory, layer 3) holding `item` and links it after `after`, or at the head when
 * `after` is 0; -1 if the allocation fails (verified). */
#include "automap.h"

int list_add(AutomapList *list, AutomapNode *after, void *item)
{
    AutomapNode *node;
    AutomapNode *next;

    if (list == 0)
        return 0;
    mem_layer_push(3, 0);
    node = mem_alloc_tracked(8);
    mem_layer_pop(3);
    if (node == 0)
        return -1;
    node->data = item;
    if (after == 0) {
        if (list->count == 0)
            list->tail = node;
        next = list->head;
        list->head = node;
        node->next = next;
    } else {
        next = after->next;
        if (next == 0)
            list->tail = node;
        node->next = next;
        after->next = node;
    }
    list->count = list->count + 1;
    return 0;
}
