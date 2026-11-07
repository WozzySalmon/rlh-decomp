/* list_remove 0x17b020: unlinks the node after `prev` (the head when `prev` is 0), gives its data in *data_out, frees the node and counts it off; 0 done (also for no list), -1 when the list is empty or there is no node after `prev` (verified). */
#include "automap.h"
#include "save.h"

int list_remove(AutomapList *list, AutomapNode *prev, void **data_out)
{
    AutomapNode *node;

    if (list == 0)
        return 0;
    if (list->count == 0)
        return -1;
    if (prev == 0) {
        node = list->head;
        *data_out = node->data;
        list->head = node->next;
        if (list->count == 1)
            list->tail = 0;
    } else {
        node = prev->next;
        if (node == 0)
            return -1;
        *data_out = node->data;
        prev->next = node->next;
        if (node->next == 0)
            list->tail = prev;
    }
    mem_layer_push(3, 0);
    mem_free_tracked(node);
    mem_layer_pop(3);
    list->count = list->count - 1;
    return 0;
}
