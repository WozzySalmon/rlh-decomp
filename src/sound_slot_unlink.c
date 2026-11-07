/* sound_slot_unlink 0x1557f0: takes an active sound out of its group's list and uncounts it. */
#include "sound.h"

void sound_slot_unlink(ActiveSound *s)
{
    ActiveSound *next = s->next;
    ActiveSound *prev = s->prev;
    int group;

    if (next) {
        next->prev = prev;
    }
    if (prev) {
        prev->next = next;
        group = s->group;
    } else {
        group = s->group;
        sound_groups[group].head = next;
    }
    sound_groups[group].count = sound_groups[group].count - 1;
}
