/* list_find 0x17aed0: the first node of the list whose data the compare callback accepts for `key`; 0 if none or no list (verified). */
#include "automap.h"

void *list_find(AutomapList *list, void *key)
{
    AutomapNode *node;

    if (list == 0)
        return 0;
    node = list->head;
    if (node == 0)
        return node;
    do {
        if (list->compare(node->data, key) != 0)
            return node;
        node = node->next;
    } while (node != 0);
    return node;
}
