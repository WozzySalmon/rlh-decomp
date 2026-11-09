/* sound_master_fade 0x15f238: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Starts a fade of the master volume (verified: disassembly): -4 if sound is off; else the target (clamped
 * 0..1) becomes the fade's end, the current volume its start, `ticks` its length and what is left of it,
 * flag 0x20 (a fade is running) is set. Returns 0. sound_master_fade_step runs it. */
#include "sound.h"

int sound_master_fade(int ticks, float target)
{
    if (!(sound_system.flags & 1))
        return -4;
    if (target < 0.0f)
        sound_system.master_fade_to = 0.0f;
    else if (target > 1.0f)
        sound_system.master_fade_to = 1.0f;
    else
        sound_system.master_fade_to = target;
    sound_system.flags |= 0x20;
    sound_system.master_fade_from = sound_system.master_volume;
    sound_system.master_fade_total = ticks;
    sound_system.master_fade_left = ticks;
    return 0;
}
