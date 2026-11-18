/* sound_slot_link 0x1557a8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the group's
 * head is loaded through a struct ActiveSound ** view: with the plain ActiveSound * spelling its alias set differs
 * from ActiveSound.prev's and the scheduler raises the table's address setup above the stores).
 * Puts an active sound at the head of its group's list and counts it. */
#include "sound.h"

void sound_slot_link(ActiveSound *s, int group)
{
    ActiveSound *head;

    s->prev = 0;
    s->group = group;
    /* SoundGroup.head is an ActiveSound *: spelled without `struct`, as sound.h has it, its alias set differs
     * from ActiveSound.prev's (struct ActiveSound *), so the store above and this load do not conflict and the
     * scheduler moves the table's address setup in front of them (verified). */
    head = *(struct ActiveSound **)&sound_groups[group].head;
    s->next = head;
    if (head)
        head->prev = s;
    sound_groups[group].head = s;
    sound_groups[group].count = sound_groups[group].count + 1;
}
