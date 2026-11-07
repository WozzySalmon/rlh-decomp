/* list_init 0x17af48: empties a list and sets its free and compare callbacks (verified). */
#include "automap.h"

void list_init(AutomapList *list, void (*free_cb)(void *), int (*compare_cb)(void *, void *))
{
    list->free_cb = free_cb;
    list->compare = compare_cb;
    list->tail = 0;
    list->count = 0;
    list->head = 0;
}
