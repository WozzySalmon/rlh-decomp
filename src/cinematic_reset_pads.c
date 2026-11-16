/* cinematic_reset_pads 0x1acb20: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Resets both ports' large motor timers and levels (time -1.0, level and decay 0, small and large flags 0;
 * verified). */
#include "input.h"

void cinematic_reset_pads(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        PadPort *p = &pad_ports[i];

        p->large_time = -1.0f;
        p->large_level_f = 0;
        p->large_decay = 0;
        p->large_level = 0;
        p->small_time = 0;
        p->small_on = 0;
    }
}
