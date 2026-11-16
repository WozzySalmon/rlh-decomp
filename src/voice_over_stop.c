/* voice_over_stop 0x155cd8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, voice_over_handle is
 * the file's own gp-relative global, so OWN(0x40f9bc) in this file).
 * Stops the current voice-over when `handle` is
 * it, or when `handle` is 0 and one is playing, and releases the ducking
 * of group 0x1f. */
#include "sound.h"

OWN(0x40f9bc, int voice_over_handle);   /* sound.h names it */

void voice_over_stop(int handle)
{
    int current = voice_over_handle;

    if (current != handle && (handle != 0 || current == 0))
        return;
    sound_handle_stop(current);
    sound_duck_release(0x1f);
    voice_over_handle = 0;
}
