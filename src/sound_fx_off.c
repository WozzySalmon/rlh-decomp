/* sound_fx_off 0x15f678: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sends the effects-off command for the voice; -4 if sound is off. */
#include "sound.h"

int sound_fx_off(int voice)
{
    if (!(sound_system.flags & 1))
        return -4;
    sndcmd_fx_off(voice);
    return 0;
}
