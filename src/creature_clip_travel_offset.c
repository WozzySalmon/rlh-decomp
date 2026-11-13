/* creature_clip_travel_offset 0x1c1660: how far the model's root frame moves
 * across a clip, as a vector: on a copy of the animation state it binds the
 * clip, reads the root position at the start and at the clip's end, then
 * rebinds the saved clip and time and restores the state. Zero when the
 * model group has no root motion. `out` gets the displacement and is
 * returned. */
#include "creature.h"
#include "maths.h"
#include "anim_hierarchy_types.h"

RwV3d *creature_clip_travel_offset(RwV3d *out, AnimState *anim, int clip)
{
    AnimState saved;
    RwV3d start, end, offset;
    Hierarchy *interp;
    float time;

    if (!model_records[anim->group].root_motion) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return out;
    }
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
    time = (float)saved.frame * FRAME_TIME;
    anim->clip = clip;
    anim->mode = saved.mode;
    anim_clip_bind(anim);
    RtAnimInterpolatorSetCurrentTime(interp, time);
    *anim = saved;
    out->x = offset.x;
    out->y = offset.y;
    out->z = offset.z;
    return out;
}
