/* sound_slot_link 0x1557a8: puts an active sound at the head of its group's list and counts it. */
#include "sound.h"

void sound_slot_link(ActiveSound *s, int group)
{
    ActiveSound *head;

    s->prev = 0;
    s->group = group;
    head = sound_groups[group].head;
    s->next = head;
    if (head)
        head->prev = s;
    sound_groups[group].head = s;
    sound_groups[group].count = sound_groups[group].count + 1;
}
