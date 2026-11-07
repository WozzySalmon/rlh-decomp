/* anim_walk_cb.h: the walk loop callback, which the export lacks (merged
 * into anim_step_run_rate); include only where it is called by address. */
#ifndef ANIM_WALK_CB_H
#define ANIM_WALK_CB_H
#include "anim_hierarchy.h"
void *anim_step_walk_cb(void *interp, AnimState *anim) AT(0x19af88);
#endif
