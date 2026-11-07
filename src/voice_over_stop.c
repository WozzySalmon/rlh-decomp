/* voice_over_stop 0x155cd8: stops the current voice-over when `handle` is
 * it, or when `handle` is 0 and one is playing, and releases the ducking
 * of group 0x1f. */
#include "sound.h"

void voice_over_stop(int handle)
{
    int current = voice_over_handle;

    if (current != handle && (handle != 0 || current == 0))
        return;
    sound_handle_stop(current);
    sound_duck_release(0x1f);
    voice_over_handle = 0;
}
