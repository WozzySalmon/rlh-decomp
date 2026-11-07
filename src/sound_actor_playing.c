/* sound_actor_playing 0x156420: the handle status of the last active sound whose
 * owner is `owner`; 0 for no owner or none found (verified). */
#include "sound.h"

int sound_actor_playing(int owner)
{
    int i;

    if (owner == 0)
        return 0;
    for (i = active_sound_count - 1; i != -1; i--) {
        if (active_sounds[i]->owner == owner)
            return sound_handle_status(active_sounds[i]->handle);
    }
    return 0;
}
