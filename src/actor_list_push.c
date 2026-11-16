/* actor_list_push 0x1956c8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the next-slot
 * pointer is a local of type struct Actor ** reused for the old first element's address, and the new first element
 * is held in a local).
 * Puts an element at the front of an intrusive
 * doubly linked list and counts it. */
#include "actor.h"

void actor_list_push(ActorList *list, Actor *element)
{
    char *base = (char *)list->link_offset;
    struct Actor **next_slot;
    Actor *new_first;

    /* nudge: the element's next-slot pointer is a local typed `struct Actor **`, and the new first element is held in
       a local; in the non-empty case the old first element's address goes through that same pointer (the permuter's
       form: the original reloads list->first after the stores, which this makes GCC do) */
    next_slot = (Actor **)(base + (int)element + 3);
    *next_slot = list->first;                                          /* next */
    *(Actor **)(base + (int)element - 1) = 0;                      /* previous */
    new_first = element;
    if (list->first != 0) {
        next_slot = &list->first;
        *(Actor **)((char *)list->link_offset + (int)*next_slot - 1) = element;
    } else
        list->last = element;
    list->first = new_first;
    list->count = list->count + 1;
}
