/* sound_fx_off 0x15f678: Sends the effects-off command for the voice; -4 if sound is off. */
#include "sound.h"

int sound_fx_off(int voice)
{
    if (!(sound_system.flags & 1))
        return -4;
    sndcmd_fx_off(voice);
    return 0;
}
