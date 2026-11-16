/* list_init 0x17af48: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the first four stores
 * in a block of their own (decomp-permuter, 2026-11-13)).
 * Empties a list and sets its free and compare callbacks (verified). */
#include "automap.h"

void list_init(AutomapList *list, void (*free_cb)(void *), int (*compare_cb)(void *, void *))
{
    do {   /* nudge: a block of its own keeps the original's store order */
        list->free_cb = free_cb;
        list->compare = compare_cb;
        list->tail = 0;
        list->count = 0;
    } while (0);
    list->head = 0;
}
