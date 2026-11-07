/* actor_list_unlink 0x195708: takes an element out of an intrusive doubly
 * linked list (head, tail or middle) and uncounts it. */
#include "actor.h"

#define LINK_NEXT(list, e) (*(Actor **)((char *)(list)->link_offset + (int)(e) + 3))
#define LINK_PREV(list, e) (*(Actor **)((char *)(list)->link_offset + (int)(e) - 1))

void actor_list_unlink(ActorList *list, Actor *element)
{
    Actor *other;

    if (element == list->first) {
        other = LINK_NEXT(list, element);
        list->first = other;
        if (other)
            LINK_PREV(list, other) = 0;
        else
            list->last = 0;
    } else if (element == list->last) {
        other = LINK_PREV(list, element);
        list->last = other;
        LINK_NEXT(list, other) = 0;
    } else {
        LINK_NEXT(list, LINK_PREV(list, element)) = LINK_NEXT(list, element);
        LINK_PREV(list, LINK_NEXT(list, element)) = LINK_PREV(list, element);
    }
    list->count = list->count - 1;
}
