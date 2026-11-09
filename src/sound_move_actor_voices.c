/* sound_move_actor_voices 0x156388: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the position parameter (3) of every active sound whose owner is `owner`, to `to`; nothing when `to`
 * is 0 (verified from the words; the first parameter is an owner key as in sound_actor_playing, the header calls it
 * a handle). */
#include "sound.h"

OWN(0x40f9b8, int active_sound_count);


void sound_move_actor_voices(int owner, RwV3d *to)
{
    unsigned int i;

    if (to == 0)
        return;
    i = active_sound_count;
    i--;
    for (; i != -1U; i--) {
        if (active_sounds[i]->owner == owner)
            sound_handle_set_param(active_sounds[i]->handle, 3, to);
    }
}
