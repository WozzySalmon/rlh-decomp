/* sound_enable_error_trap 0x15f5e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets flags bit 10 (verified: disassembly; effect inferred from the port's note: later status checks call
 * the error callback): -4 if sound is off; -5 if the bit is set already; else sets it and returns 0. */
#include "sound.h"

int sound_enable_error_trap(void)
{
    if (!(sound_system.flags & 1))
        return -4;
    if ((sound_system.flags >> 10) & 1)
        return -5;
    sound_system.flags |= 0x400;
    return 0;
}
