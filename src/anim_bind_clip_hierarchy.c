/* anim_bind_clip_hierarchy 0x19cc70: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the group
 * record read through a model_records pointer local builds the original's base 0x3650c0 and +0x74, and the second
 * mode read in a block of its own takes a0).
 * Starts the lower clip on the model's frame animation: stops the playing one (blending its pose into the "blend"
 * track first when mode 0x10 is set), picks the start time (loop frame 0x40, frame counter 0x400, one frame 0x800)
 * and starts the clip's animation by its name (anim_clip_special_rate's name) with the record's rate; on success
 * marks it playing and samples the root (or, for modes 0x808, restarts at once). Ends by clearing the frame
 * counter and loading the group's start record. */
#include "anim_frames.h"
#include "anim_hierarchy_types.h"
#include "anim.h"
#include "renderware.h"


void anim_bind_clip_hierarchy(AnimState *anim)
{
    void *clump = anim->clump;
    float t;

    anim->mode &= ~ANIM_BOUND;
    if (anim->playing) {
        anim_clip_start(anim, 0);
        if (anim->mode & ANIM_CROSSFADE) {
            const char *name = anim_clip_special_rate(anim->clip);

            anim_frames_pose_to_keys(clump, name, anim_upper_track_name, anim->root_frame);
            rw_frameanim_start_named(clump, anim_upper_track_name, anim->rate * FRAME_TIME, 1, 0);
            anim->playing = 1;
        }
    }
    if (!anim->playing && clump) {
        unsigned int mode = anim->mode;
        t = 0.0f;
        anim->mode = mode & ~ANIM_CROSSFADE;
        if (mode & ANIM_FROM_LOOP)
            t = (float)anim->record->loop_frame * FRAME_TIME;
        {
            unsigned int from = anim->mode;

            if (from & ANIM_FROM_FRAME)
                t = (float)anim->frame * FRAME_TIME;
            if (from & ANIM_FROM_LAST)
                t = FRAME_TIME;
        }
        if (rw_frameanim_start_named(clump, anim_clip_special_rate(anim->clip), t,
                                     ((int)anim->mode >> 2 ^ 1) & 1, 0)) {
            mode = anim->mode;
            if (mode & 0x808) {
                anim->mode = mode & ~0x808u;
                anim_clip_start(anim, 0);
            } else {
                anim->playing = 1;
                if (anim->root_frame)
                    anim_root_sample(anim);
            }
        }
    }
    anim->frame = 0;
    {
        ModelRecord *r = &model_records[anim->group];

        anim->record = (ClipRecord *)r->start_record;
    }
}
