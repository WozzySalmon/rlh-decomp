/* anim_bind_clip_hierarchy 0x19cc70: starts the lower clip on the model's frame animation: stops the playing one (blending its pose into the "blend" track first when mode 0x10 is set), picks the start time (loop frame 0x40, frame counter 0x400, one frame 0x800) and starts the clip's animation by its name (anim_clip_special_rate's word) with the record's rate; on success marks it playing and samples the root (or, for modes 0x808, restarts at once). Ends by clearing the frame counter and loading the group's start record. */
#include "anim_frames.h"

int rw_frameanim_start_named(void *clump, const char *name, float time, int loop, int a3);   /* 0x219708: returns success (inferred) */
void anim_clip_start(AnimState *anim, const char *name);                                   /* 0x19ced0 */
int anim_root_sample(AnimState *anim);                                                     /* 0x19d7f8 */

void anim_bind_clip_hierarchy(AnimState *anim)
{
    void *clump = anim->clump;
    float t;

    anim->mode &= ~ANIM_BOUND;
    if (anim->playing) {
        anim_clip_start(anim, 0);
        if (anim->mode & ANIM_CROSSFADE) {
            const char *name = (const char *)anim_clip_special_rate(anim->clip);

            anim_clump_pose_to_keys(clump, name, anim_upper_track_name, anim->root_frame);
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
        mode = anim->mode;
        if (mode & ANIM_FROM_FRAME)
            t = (float)anim->frame * FRAME_TIME;
        if (mode & ANIM_FROM_LAST)
            t = FRAME_TIME;
        if (rw_frameanim_start_named(clump, (const char *)anim_clip_special_rate(anim->clip), t,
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
    anim->record = (ClipRecord *)model_groups[anim->group].start_record;
}
