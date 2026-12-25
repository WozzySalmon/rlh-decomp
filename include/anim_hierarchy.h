/* anim_hierarchy.h: anim_hierarchy_types.h plus two globals of the pose code. */
#ifndef ANIM_HIERARCHY_H
#define ANIM_HIERARCHY_H
#include "anim_hierarchy_types.h"

extern float unit_axis_x[4] AT(0x341c30);   /* 1, 0, 0, 0 (verified from the image) */
extern Hierarchy *aim_blend_interp AT(0x410224);   /* the interpolator for the aim clips, made on first use (verified) */

#endif
