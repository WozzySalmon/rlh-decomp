/* voice_over_tick 0x155d18: once the current voice-over's sound handle no
 * longer reports playing, stops the voice-over (verified). */
#include "sound.h"

void voice_over_tick(void)
{
    if (voice_over_handle != 0 && sound_handle_status(voice_over_handle) == 0)
        voice_over_stop(voice_over_handle);
}
