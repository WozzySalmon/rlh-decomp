/* sound_stop_matching 0x155e28: for each active sound whose owner is `owner`
 * (0 = any) and category is `category` (0x265 = any), stops it, fading over
 * `seconds` when that is at least a millisecond, and releases its group's
 * ducking (verified). Goes from the last active sound to the first. */
#include "sound.h"

void sound_stop_matching(int owner, int category, float seconds)
{
    unsigned int ms = (unsigned int)(seconds * 1000.0f);
    int i;
    ActiveSound *s;

    for (i = active_sound_count - 1; i != -1; i--) {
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
