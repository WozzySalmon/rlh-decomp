/* sound_slot_unlink 0x1557f0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/sound_slot_unlink.c)).
 * Takes an active sound out of its group's list and uncounts it. */
#include "sound.h"

void sound_slot_unlink(ActiveSound *s)
{
    ActiveSound *next = s->next;
    ActiveSound *prev = s->prev;
    int group;

    /* nudge: the fields read again through s, not the copies above, as the original does */
    if (next) {
        next->prev = s->prev;
    }
    if (s->prev) {
        s->prev->next = s->next;
        group = s->group;
    } else {
        group = s->group;
        sound_groups[group].head = s->next;
    }
    sound_groups[group].count = sound_groups[group].count - 1;
}
