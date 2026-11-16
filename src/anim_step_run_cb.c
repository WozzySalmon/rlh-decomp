/* anim_step_run_cb 0x19afb8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The run loop callback: steps the run rate with flag 1, returns its first argument. */
#include "anim_hierarchy.h"
#include "anim_hierarchy_types.h"


void *anim_step_run_cb(void *interp, AnimState *anim)
{
    anim_step_run_rate(interp, anim, 1);
    return interp;
}
