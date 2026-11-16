/* sound_lip_finished 0x155dc8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, writing the handle
 * test as if/else with the return in each arm puts the zero return after the call path (beq on zero), as the
 * original has it).
 * 1 when the handle exists and its state is 6, else 0 (verified). */
#include "sound.h"

int sound_lip_finished(int handle)
{
    if (handle != 0)
        return sound_handle_state(handle) == 6;
    else
        return 0;
}
