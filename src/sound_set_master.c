/* sound_set_master 0x15f3d8: UNCHECKED (match_check.py: NO MATCH, ours 66 words, original 64; the only change is 1 assembler nop after mfc1 that the game's has not (and the tolerated mtc1 one), otherwise the same instructions).
 * Sets the master volume at once (verified: disassembly): the volume is clamped 0..1 and stored as both the
 * current master volume and the fade's end; a running fade (flag 0x20) is cancelled; the volume x 16383
 * (clamped 0..16383) is sent to both channels with sndcmd_set_master. Returns 0. Unlike the other two it
 * does not check the sound system is on. */
#include "sound.h"

int sound_set_master(float volume)
{
    int t;
    int u;
    short left;
    short right;
    float v;

    if (volume < 0.0f)
        v = 0.0f;
    else if (volume > 1.0f)
        v = 1.0f;
    else
        v = volume;
    volume = v;
    sound_system.flags = (int)sound_system.flags & -33;
    sound_system.master_volume = volume;
    sound_system.master_fade_to = volume;
    t = (int)(volume * 16383.0f);
    if ((short)t >= 0)
        left = ((short)t < 16384) ? t : 16383;
    else
        left = 0;
    u = (int)(sound_system.master_volume * 16383.0f);
    if ((short)u >= 0)
        right = ((short)u < 16384) ? u : 16383;
    else
        right = 0;
    sndcmd_set_master(left, right);
    return 0;
}
