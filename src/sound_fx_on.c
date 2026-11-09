/* sound_fx_on 0x15f6b0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sends the effects-on command for the voice (verified: disassembly): -4 if sound is off, else 0. The
 * header's prototype says void; the original returns the code (inferred from v0 set after the call). */
#include "sound.h"

int sound_fx_on(int voice)
{
    if (!(sound_system.flags & 1))
        return -4;
    sndcmd_fx_on(voice);
    return 0;
}
