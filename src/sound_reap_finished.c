/* sound_reap_finished 0x1562c8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the walk is
 * a for loop with a while inside it, in place of the rotated goto loop).
 * Removes the active sounds whose handle has finished: unlinks each from its group, and swaps it with the last
 * entry of the active list, which is dropped from the count; the swapped-in entry is tested at the same index
 * before the index goes on (verified). */
#include "sound.h"

OWN(0x40f9b8, int active_sound_count);   /* the count is gp-relative in this file (verified) */

void sound_reap_finished(void)
{
    unsigned int i;
    ActiveSound *last;

    for (i = 0; i < (unsigned int)active_sound_count; i++) {
        while (i < (unsigned int)active_sound_count && sound_handle_status(active_sounds[i]->handle) == 0) {
            sound_slot_unlink(active_sounds[i]);
            active_sound_count--;
            last = active_sounds[active_sound_count];
            active_sounds[active_sound_count] = active_sounds[i];
            active_sounds[i] = last;
        }
    }
}
