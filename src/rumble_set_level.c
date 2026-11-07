/* rumble_set_level 0x1acb68: leaves a one-shot large motor level for the port and flags it pending (verified). */
#include "input.h"

void rumble_set_level(int port, float level)
{
    RumbleCue *c = &rumble_cues[port];

    c->level = level;
    c->pending = 1;
}
