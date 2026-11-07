/* clip_event_sound 0x155f18: sets the volume (param 6, ramp in ms) of every
 * active sound whose owner is `sound` (0 = any) and category is `id`
 * (0x265 = any) (verified). */
#include "sound.h"

void clip_event_sound(int sound, int id, float volume)
{
    unsigned int ms = (unsigned int)(volume * 1000.0f);
    int i;
    ActiveSound *s;

    for (i = active_sound_count - 1; i != -1; i--) {
        s = active_sounds[i];
        if (s->owner != sound && sound != 0)
            continue;
        if (id != 0x265 && s->category != id)
            continue;
        sound_handle_set_volume(s->handle, 6, ms);
    }
}
