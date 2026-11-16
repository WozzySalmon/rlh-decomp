/* sound_actor_playing 0x156420: byte for byte the original's (match_check.py: MATCH, 2026-11-12, i counted down
 * from a separate active_sound_count decrement as unsigned gives the original's -1 constant, and the count is the
 * file's own gp-relative data (OWN)).
 * The handle status of the last active sound whose
 * owner is `owner`; 0 for no owner or none found (verified). */
#include "sound.h"

OWN(0x40f9b8, int active_sound_count);

int sound_actor_playing(int owner)
{
    unsigned int i;

    if (owner == 0)
        return 0;
    i = active_sound_count;
    i--;
    for (; i != -1; i--) {
        if (active_sounds[i]->owner == owner)
            return sound_handle_status(active_sounds[i]->handle);
    }
    return 0;
}
