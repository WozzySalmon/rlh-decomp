/* sound_reap_finished 0x1562c8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the file's own gp-relative count, a rotated goto loop with the test as a variable, the index's own offset local, and pins on i, next and the element pointer reproduce the original's 47 words (MATCH)).
 * Removes the active sounds whose handle has
 * finished: unlinks each from its group, and swaps it with the last entry
 * of the active list, which is dropped from the count (verified). */
#include "sound.h"

OWN(0x40f9b8, int active_sound_count);   /* the count is gp-relative in this file (verified) */

void sound_reap_finished(void)
{
    /* The original keeps i and i+1 in s1 and s3, and the element pointer in v1. */
    register unsigned int i asm("$17") = 0;
    register unsigned int next asm("$19");
    register ActiveSound *s asm("$3");
    ActiveSound *last;
    unsigned int more;
    int n;

    if (active_sound_count == 0)
        return;
    /* nudge: keep i in s1 for the addiu that forms next in the branch's delay slot. */
    asm("" : "=r"(i) : "0"(i));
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
        /* nudge: keep the count reload and the next update at the back edge. */
        asm volatile("");
        next = i + 1;
        if (i < (unsigned int)active_sound_count)
            goto test;
        return;
    }
}
