/* sound_reap_finished 0x1562c8: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 47 words, original 47;
 * the index + 1 and the table address are built in another order, and the table entry's pointer and the loaded
 * sound swap v0 and v1; 2026-11-20: was a forced match, its register pin and empty asm dropped by the owner's rule
 * of 2026-11-19). The forced match's notes: the file's own gp-relative count, a rotated goto loop with the test as
 * a variable, the index's own offset local, and a pin on the element pointer reproduce the original's 47 words.
 * Removes the active sounds whose handle has
 * finished: unlinks each from its group, and swaps it with the last entry
 * of the active list, which is dropped from the count (verified). */
#include "sound.h"

OWN(0x40f9b8, int active_sound_count);   /* the count is gp-relative in this file (verified) */

void sound_reap_finished(void)
{
    /* The element pointer stays in v1. */
    unsigned int i = 0;
    unsigned int next;
    ActiveSound *s;
    ActiveSound *last;
    unsigned int more;
    int n;

    if (active_sound_count == 0)
        return;
    next = i + 1;
    for (;;) {
        goto test;
reap:
        sound_slot_unlink(active_sounds[i]);
        n = active_sound_count - 1;
        active_sound_count = n;
        last = active_sounds[n];
        active_sounds[n] = active_sounds[i];
        active_sounds[i] = last;
test:
        more = i < (unsigned int)active_sound_count;
        if (!more)
            goto advance;
        {
            /* The index shift is the branch's delay-slot instruction. */
            unsigned int off = i << 2;
            s = *(ActiveSound **)((char *)active_sounds + off);
        }
        if (sound_handle_status(s->handle) == 0)
            goto reap;
advance:
        i = next;
        next = i + 1;
        if (i < (unsigned int)active_sound_count)
            goto test;
        return;
    }
}
