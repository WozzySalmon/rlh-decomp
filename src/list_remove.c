/* list_remove 0x17b020: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since each arm reads the
 * data through the list expression before copying the node into the variable the calls need, the else arm tests
 * prev->next before assigning node and keeps node->next in a local).
 * Unlinks the node after `prev` (the head when `prev` is 0), gives its data in *data_out, frees it and counts it off; 0 done (also for no list), -1 when the list is empty or there is no node after `prev` (verified).
 * Each arm reads the data through the list expression before it copies the node into the variable the calls
 * need: the original's unlink reads `node->data` from the register the load went into and `node->next` from the
 * copy (verified: the head arm's lw 0(v0) and lw 4(s1) after the daddu). The else arm tests prev->next before
 * assigning node, so the test and the assignment share one load, and keeps node->next in a local so one load
 * serves the unlink and the tail test (verified: one lw 4(s1) for both). */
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
        *data_out = list->head->data;
        node = list->head;
        list->head = node->next;
        if (list->count == 1)
            list->tail = 0;
    } else {
        AutomapNode *next;

        if (prev->next == 0)
            return -1;
        *data_out = prev->next->data;
        node = prev->next;
        next = node->next;
        prev->next = next;
        if (next == 0)
            list->tail = prev;
    }
    mem_layer_push(3, 0);
    mem_free_tracked(node);
    mem_layer_pop(3);
    list->count = list->count - 1;
    return 0;
}
