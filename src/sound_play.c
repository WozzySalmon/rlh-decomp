/* sound_play 0x15fc50: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Makes a handle for the descriptor (sound_descriptor_volume) and starts it; returns the handle, or -4 if sound is
 * off. */
#include "sound.h"

int sound_play(void *descriptor, int a1)
{
    int handle;

    if (!(sound_system.flags & 1))
        return -4;
    handle = sound_descriptor_volume(descriptor, a1);
    sound_handle_start(handle);
    return handle;
}
