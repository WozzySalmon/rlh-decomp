/* sound_master_fade_step 0x15c948: one tick of the master volume fade (from -> to over master_fade_total ticks; flag 0x20 cleared at its end), then sends the master volume x 16383, clamped to 0..16383, as both channels. */
#include "sound.h"

static int master_level(void)
{
    int n = (int)(sound_system.master_volume * 16383.0f);
    short s = (short)n;

    if (s < 0)
        return 0;
    if (!(s < 16384))
        n = 16383;
    return (short)n;
}

void sound_master_fade_step(void)
{
    float t = (float)sound_system.master_fade_left / (float)sound_system.master_fade_total;
    int left = sound_system.master_fade_left - (int)sound_system.tick;

    sound_system.master_fade_left = left;
    if (left <= 0) {
        sound_system.flags &= ~0x20;
        sound_system.master_volume = sound_system.master_fade_to;
    } else {
        sound_system.master_volume = sound_system.master_fade_from * t + sound_system.master_fade_to * (1.0f - t);
    }
    {
        int a = master_level();
        int b = master_level();

        sndcmd_set_master(a, b);
    }
}
