/* sound_set_output_mode 0x15ea90: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets sound_system.output_mode: -4 if sound is off, -2 unless the mode is 1 to 3, else stores it and returns 0
 * (verified: disassembly; the 1-3 range is what the unsigned test (mode - 1) < 3 says). */
#include "sound.h"

int sound_set_output_mode(int mode)
{
    if (!(sound_system.flags & 1))
        return -4;
    if ((unsigned int)(mode - 1) >= 3)
        return -2;
    sound_system.output_mode = mode;
    return 0;
}
