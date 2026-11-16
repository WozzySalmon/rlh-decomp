/* rumble_set_level 0x1acb68: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the two stores
 * are written as two separate rumble_cues[port] accesses, pending first, then level (GCC then makes two address
 * adds)).
 * Leaves a one-shot large motor level for the port and flags it pending (verified). */
#include "input.h"

void rumble_set_level(int port, float level)
{
    rumble_cues[port].pending = 1;
    rumble_cues[port].level = level;
}
