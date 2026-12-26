/* creature_clip_travel_length 0x1c1428: How far the model's root frame moves across a clip: on a copy of the animation
 * state it binds the clip, reads the root position at the start and at the clip's end, then rebinds the saved clip and
 * time and restores the state. 0 when the model group has no root motion. Returns the length of the displacement
 * (VU0).
 * Written this way to match: the animation record's copies are plain struct copies, the game's 8-byte-aligned ld/sd
 * loop (AnimState is 8-aligned in anim.h), the sample buffer is 16-aligned and the length inline reads it where it is,
 * the model record is a pointer local, and the displacement is computed in the sample buffer and copied out before the
 * length. */
#include "creature.h"
#include "maths.h"
#include "anim_hierarchy_types.h"

float creature_clip_travel_length(AnimState *anim, int clip)
{
    AnimState saved;
    RwV3d start;                             /* the root position at the clip's start */
    RwV3d moved;                             /* the end sample copies here a second time and nothing reads it (the original's stores) */
    RwV3d offset;                            /* the displacement */
    RwV3d end __attribute__((aligned(16)));  /* the sample buffer, and the vector measured at the end */
    RwV3d *out;                              /* the sample buffer, seen as the vector the length is taken on */
    Hierarchy *interp;
    float time;

    ModelRecord *record = &model_records[anim->group];

    if (!record->root_motion)
        return 0.0f;
    interp = anim->interp;
    saved = *anim;
    anim->clip = clip;
    anim->mode = 0;
    anim_clip_bind(anim);
    anim_bone_position(&end, anim);
    start.x = end.x;
    start.y = end.y;
    start.z = end.z;
    RtAnimInterpolatorSetCurrentTime(interp, interp->anim->duration);
    anim_bone_position(&end, anim);
    moved.x = end.x;
    moved.y = end.y;
    moved.z = end.z;
    end.x = end.x - start.x;
    end.y = end.y - start.y;
    end.z = end.z - start.z;
    offset.x = end.x;
    offset.y = end.y;
    offset.z = end.z;
    time = (float)saved.frame * FRAME_TIME;
    anim->clip = clip;
    anim->mode = saved.mode;
    anim_clip_bind(anim);
    RtAnimInterpolatorSetCurrentTime(interp, time);
    *anim = saved;
    out = &end;                              /* the displacement goes back into the sample buffer */
    out->x = offset.x;
    out->y = offset.y;
    out->z = offset.z;
    return vu0_length_at(out);
}
