/* list_find 0x17aed0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since a while loop with a
 * trailing return node gives the original's separate node==0 exit and non-rotated loop).
 * The first node of the list whose data the compare callback accepts for `key`; 0 if none or no list (verified).
 */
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
