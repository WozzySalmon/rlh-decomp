/* actor_list_unlink 0x195708: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the middle
 * case reads the element's links through one pointer into the link pair (link[1] is the next), and each end case
 * has its own local).
 * Takes an element out of an intrusive doubly
 * linked list (head, tail or middle) and uncounts it. */
#include "actor.h"

#define LINK_NEXT(list, e) (*(Actor **)((char *)(list)->link_offset + (int)(e) + 3))
#define LINK_PREV(list, e) (*(Actor **)((char *)(list)->link_offset + (int)(e) - 1))

void actor_list_unlink(ActorList *list, Actor *element)
{
    if (element == list->first) {
        Actor *other;

        other = LINK_NEXT(list, element);
        list->first = other;
        if (other)
            LINK_PREV(list, other) = 0;
        else
            list->last = 0;
    } else if (element == list->last) {
        Actor *other;

        other = LINK_PREV(list, element);
        list->last = other;
        LINK_NEXT(list, other) = 0;
    } else {
        char *p = (char *)list->link_offset + (int)element;
        Actor **link = (Actor **)(p - 1);

        LINK_NEXT(list, *(Actor **)(p - 1)) = link[1];
        LINK_PREV(list, link[1]) = *(Actor **)(p - 1);
    }
    list->count = list->count - 1;
}
