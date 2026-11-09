/* sound_set_master_db 0x15f2b8: UNCHECKED (match_check.py: NO MATCH, 38 words differ, ours 74 words, original 72; the only change is 2 assembler nops after mfc1 that the game's has not, otherwise the same instructions).
 * Sets the master volume from a decibel step (verified: disassembly): -4 if sound is off; -47 is silence (0),
 * else the step is clamped -40..6 and looked up with sound_gain. The new volume is also the fade's end
 * (master_fade_to), a running fade (flag 0x20) is cancelled, and the volume x 16383 (clamped 0..16383) is
 * sent to both channels with sndcmd_set_master. Returns 0. */
#include "sound.h"

int sound_set_master_db(int db)
{
    int t;
    short left;
    short right;

    if (!(sound_system.flags & 1))
        return -4;
    if (db == -47) {
        sound_system.master_volume = 0.0f;
    } else {
        if (db >= -40) {
            int top = 6;

            if (db >= 7)
                db = top;
        } else {
            db = -40;
        }
        sound_system.master_volume = sound_gain(db, 0);
    }
    sound_system.master_fade_to = sound_system.master_volume;
    sound_system.flags = (int)sound_system.flags & -33;
    t = (int)(sound_system.master_volume * 16383.0f);
    if ((short)t >= 0)
        left = ((short)t < 16384) ? t : 16383;
    else
        left = 0;
    t = (int)(sound_system.master_volume * 16383.0f);
    if ((short)t >= 0)
        right = ((short)t < 16384) ? t : 16383;
    else
        right = 0;
    sndcmd_set_master(left, right);
    return 0;
}
