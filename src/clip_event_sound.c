/* clip_event_sound 0x155f18: byte for byte the original's (match_check.py: MATCH, 2026-11-12, unsigned countdown
 * (--i != -1 with 0xffffffff) and active_sound_count declared OWN, so it loads gp-relative, with i assigned before
 * ms).
 * Sets the volume (param 6, ramp in ms) of every active sound whose owner is
 * `sound` (0 = any) and category is `id` (0x265 = any) (verified).
 * `i` is unsigned and counted down with `--i != -1`, so -1 is 0xffffffff
 * (lui + ori): the decrement stays in the loop's latch and the two
 * `continue` branches get a nop delay slot, as the original's do. */
#include "sound.h"

OWN(0x40f9b8, int active_sound_count);   /* sound.h names it */

void clip_event_sound(int sound, int id, float volume)
{
    unsigned int ms;
    unsigned int i;
    ActiveSound *s;

    i = active_sound_count;
    ms = (unsigned int)(volume * 1000.0f);
    while (--i != -1) {
        s = active_sounds[i];
        if (s->owner != sound && sound != 0)
            continue;
        if (id != 0x265 && s->category != id)
            continue;
        sound_handle_set_volume(s->handle, 6, ms);
    }
}
