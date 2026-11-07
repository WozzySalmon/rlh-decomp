/* actor_list_push 0x1956c8: puts an element at the front of an intrusive
 * doubly linked list and counts it. */
#include "actor.h"

void actor_list_push(ActorList *list, Actor *element)
{
    char *base = (char *)list->link_offset;
    Actor *first = list->first;

    *(Actor **)(base + (int)element + 3) = first;      /* next */
    *(Actor **)(base + (int)element - 1) = 0;          /* previous */
    if (list->first != 0)
        *(Actor **)((char *)list->link_offset + (int)list->first - 1) = element;
    else
        list->last = element;
    list->first = element;
    list->count = list->count + 1;
}
