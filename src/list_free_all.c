/* list_free_all 0x17ae60: Removes every node, passing each one's data to the free callback if there is one, then
 * clears the list header (20 bytes) (verified). */
#include "automap.h"

void list_free_all(AutomapList *list)
{
    void *data;

    if (list == 0)
        return;
    while (list->count > 0) {
        if (list_remove(list, 0, &data) == 0 && list->free_cb != 0)
            list->free_cb(data);
    }
    memset(list, 0, 20);
}
