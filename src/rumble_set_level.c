/* rumble_set_level 0x1acb68: Leaves a one-shot large motor level for the port and flags it pending (verified).
 * Written this way to match: the two stores are written as two separate rumble_cues[port] accesses, pending first,
 * then level (GCC then makes two address adds). */
#include "input.h"

void rumble_set_level(int port, float level)
{
    rumble_cues[port].pending = 1;
    rumble_cues[port].level = level;
}
