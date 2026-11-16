/* sound_master_fade_step 0x15c948: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * clamp is the sound_set_master shape (a short local from a ternary on (short)t, tested with (short)t >= 0)
 * declared static __inline__ so GCC 2.9 inlines both copies, the flag clear is (int)sound_system.flags & -33 (one
 * addiu -33, not lui/ori), and sndcmd_set_master is called with two master_level() arguments so the results land
 * in a0 and a1).
 * One tick of the master volume fade (from -> to over master_fade_total ticks; flag 0x20 cleared at its end), then
 * sends the master volume x 16383, clamped to 0..16383, as both channels. */
#include "sound.h"

static __inline__ int master_level(void)
{
    int t = (int)(sound_system.master_volume * 16383.0f);
    short level;

    if ((short)t >= 0)
        level = ((short)t < 16384) ? t : 16383;
    else
        level = 0;
    return level;
}

void sound_master_fade_step(void)
{
    float t = (float)sound_system.master_fade_left / (float)sound_system.master_fade_total;
    int left = sound_system.master_fade_left - (int)sound_system.tick;

    sound_system.master_fade_left = left;
    if (left <= 0) {
        sound_system.flags = (int)sound_system.flags & -33;
        sound_system.master_volume = sound_system.master_fade_to;
    } else {
        sound_system.master_volume = sound_system.master_fade_from * t + sound_system.master_fade_to * (1.0f - t);
    }
    sndcmd_set_master(master_level(), master_level());
}
