/* creature_clip_travel_offset 0x1c1660: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * animation record is 8-aligned in the original (it copies the state with plain ld/sd, ours checks for 4 with
 * ldl/ldr), the header change proposed in build/pass2/r654/proposal/include/anim.h).
 * How far the model's root frame moves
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
    RwV3d start;                    /* the root position at the clip's start */
    AnimState saved;                /* the state before the bind, restored at the end */
    RwV3d end;                      /* the second sample, kept (dead: the diff reads sample) */
    RwV3d offset;                   /* the displacement across the clip */
    RwV3d sample;                   /* anim_bone_position's buffer */
    Hierarchy *interp;              /* anim->interp, read once */
    float time;                     /* the saved frame as seconds, kept across the rebind */

    ModelRecord *record = &model_records[anim->group];   /* the group's 0xc0-byte record (verified: the original builds its base once) */

    if (!record->root_motion) {
        start.x = 0.0f;
        start.y = 0.0f;
        start.z = 0.0f;
        out->x = start.x;
        out->y = start.y;
        out->z = start.z;
    } else {
        interp = anim->interp;
        saved = *anim;
        anim->clip = clip;
        anim->mode = 0;
        anim_clip_bind(anim);
        anim_bone_position(&sample, anim);
        start.x = sample.x;
        start.y = sample.y;
        start.z = sample.z;
        RtAnimInterpolatorSetCurrentTime(interp, interp->anim->duration);
        anim_bone_position(&sample, anim);
        end.x = sample.x;
        end.y = sample.y;
        end.z = sample.z;
        sample.x = sample.x - start.x;
        sample.y = sample.y - start.y;
        sample.z = sample.z - start.z;
        offset.x = sample.x;
        offset.y = sample.y;
        offset.z = sample.z;
        time = (float)saved.frame * FRAME_TIME;
        anim->clip = clip;
        anim->mode = saved.mode;
        anim_clip_bind(anim);
        RtAnimInterpolatorSetCurrentTime(interp, time);
        *anim = saved;
        out->x = offset.x;
        out->y = offset.y;
        out->z = offset.z;
    }
    return out;
}
