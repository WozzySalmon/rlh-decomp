/* motion_blur_set 0x1ba0f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts a motion blur change (inferred): stores the target strength and the duration, copies the
 * current strength to blend from, and switches the effect on (verified: the stores). */
#include "screenfx.h"
#include "script_actions.h"

void motion_blur_set(float a, float b)
{
    motion_blur.active = 1;
    motion_blur.target = a;
    motion_blur.from = motion_blur.current;
    motion_blur.duration_copy = b;
    motion_blur.duration = b;
}
