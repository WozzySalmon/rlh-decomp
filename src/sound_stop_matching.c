/* sound_stop_matching 0x155e28: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the file's
 * own gp-relative active_sound_count (OWN), an unsigned countdown compared with 0xffffffff, and i loaded before
 * the ms conversion and decremented after it).
 * For each active sound whose owner is `owner`
 * (0 = any) and category is `category` (0x265 = any), stops it, fading over
 * `seconds` when that is at least a millisecond, and releases its group's
 * ducking (verified). Goes from the last active sound to the first. */
#include "sound.h"

OWN(0x40f9b8, int active_sound_count);            /* the count (verified: gp-relative here; the header's name) */

void sound_stop_matching(int owner, int category, float seconds)
{
    unsigned int i;
    unsigned int ms;
    ActiveSound *s;

    i = active_sound_count;
    ms = (unsigned int)(seconds * 1000.0f);
    i--;
    for (; i != 0xffffffff; i--) {
        s = active_sounds[i];
        if (s->owner != owner && owner != 0)
            continue;
        if (category != 0x265 && s->category != category)
            continue;
        if (ms)
            sound_handle_mute(s->handle, ms);
        else
            sound_handle_stop(s->handle);
        sound_duck_release(s->group);
    }
}
