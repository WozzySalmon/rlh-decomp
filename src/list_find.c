/* list_find 0x17aed0: The first node of the list whose data the compare callback accepts for `key`; 0 if none or no
 * list (verified).
 * Written this way to match: a while loop with a trailing return node gives the original's separate node==0 exit and
 * non-rotated loop. */
#include "automap.h"

void *list_find(AutomapList *list, void *key)
{
    AutomapNode *node;

    if (list == 0)
        return 0;
    node = list->head;
    while (node != 0) {
        if (list->compare(node->data, key) != 0)
            return node;
        node = node->next;
    }
    return node;
}
