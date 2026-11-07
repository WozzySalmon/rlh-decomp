/* anim_step_run_cb 0x19afb8: the run loop callback: steps the run rate with flag 1, returns its first argument. */
#include "anim_hierarchy.h"

void anim_step_run_rate(Hierarchy *interp, AnimState *anim, int flag);   /* 0x19af48 */

void *anim_step_run_cb(void *interp, AnimState *anim)
{
    anim_step_run_rate(interp, anim, 1);
    return interp;
}
