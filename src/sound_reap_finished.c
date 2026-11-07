/* sound_reap_finished 0x1562c8: removes the active sounds whose handle has
 * finished: unlinks each from its group, and swaps it with the last entry
 * of the active list, which is dropped from the count (verified). */
#include "sound.h"

void sound_reap_finished(void)
{
    unsigned int i = 0;

    while (i < (unsigned int)active_sound_count) {
        ActiveSound *s = active_sounds[i];
        ActiveSound *last;
        int n;

        if (sound_handle_status(s->handle) != 0) {
            i++;
            continue;
        }
        sound_slot_unlink(active_sounds[i]);
        n = active_sound_count - 1;
        active_sound_count = n;
        last = active_sounds[n];
        active_sounds[n] = active_sounds[i];
        active_sounds[i] = last;
    }
}
