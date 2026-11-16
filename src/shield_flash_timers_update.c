/* shield_flash_timers_update 0x1b9ad8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the step
 * is a named local the original keeps in a register from the top, and the inner loop is a for with only the active
 * flag guarded: its own entry test is the original's flash-count test).
 * Adds 1/30 s to every flash timer of the shield effects in use.
 * step: the original loads the constant once at the top and keeps it in $f1 (a local does that; written inline it
 * comes out in the inner loop). Only the active flag is tested here: the original's flash count test is the inner
 * loop's own entry test, and with a second `count` guard the loop is entered twice-over and comes out longer. */
#include "shield.h"

void shield_flash_timers_update(void)
{
    float step = 1.0f / 30.0f;
    int i;
    unsigned int j;

    for (i = 0; i < 4; i++) {
        if (!shield_effects[i].active)
            continue;
        for (j = 0; j < shield_effects[i].flash_count; j++)
            shield_effects[i].flashes[j].timer += step;
    }
}
