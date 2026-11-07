/* creature_clip_travel_length 0x1c1428: how far the model's root frame moves
 * across a clip: on a copy of the animation state it binds the clip, reads
 * the root position at the start and at the clip's end, then rebinds the
 * saved clip and time and restores the state. 0 when the model group has no
 * root motion. Returns the length of the displacement (VU0). */
#include "creature.h"
#include "maths.h"
#include "anim_hierarchy_types.h"

float creature_clip_travel_length(AnimState *anim, int clip)
{
    AnimState saved;
    RwV3d start, end, offset;
    Hierarchy *interp;

    if (!model_records[anim->group].root_motion)
        return 0.0f;
    interp = anim->interp;
    saved = *anim;
    anim->clip = clip;
    anim->mode = 0;
    anim_clip_bind(anim);
    anim_bone_position(&end, anim);
    start = end;
    RtAnimInterpolatorSetCurrentTime(interp, interp->anim->duration);
    anim_bone_position(&end, anim);
    offset.x = end.x - start.x;
    offset.y = end.y - start.y;
    offset.z = end.z - start.z;
    anim->clip = clip;
    anim->mode = saved.mode;
    anim_clip_bind(anim);
    RtAnimInterpolatorSetCurrentTime(interp, (float)saved.frame * 0.033333335f);
    *anim = saved;
    return vu0_vec3_length(&offset);
}
