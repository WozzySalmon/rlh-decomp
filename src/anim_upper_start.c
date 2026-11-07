/* anim_upper_start 0x19c170: binds the upper layer's clip (+0x50) to the model's hierarchy record (making the record's upper interpolator, rec[3], on first use), sets the start time (the loop frame when upper_mode has 0x40), marks it playing and stores the frame counter (the start time in frames). Without a record clip it just stops the layer. */
#include "anim_hierarchy_types.h"

void anim_upper_reset(AnimState *anim);        /* 0x19b5c8 */
void anim_upper_bind(AnimState *anim);         /* 0x19b250 */
void *anim_clip_find(int group, int clip, ClipRecord **record);
int rw_hanim_id_to_index(void *interp, int id);                       /* 0x2169c0 */
void *rw_interp_sub_create(void *interp, int index, int a2, int a3);  /* 0x2150b8: args inferred */
void anim_upper_loop_cb(void);                 /* 0x19ad88 */

void anim_upper_start(AnimState *anim)
{
    float t = 0.0f;
    Hierarchy *interp = anim->interp;
    HierarchyRecord *rec;
    void *clip;

    anim->upper_mode &= ~ANIM_BOUND;
    anim_bind_instance = anim->instance;
    if (anim->instance)
        interp = anim_hierarchy(anim);
    if (interp) {
        rec = anim_hierarchy_record_find(interp);
        if (!rec->upper)
            rec->upper = (Hierarchy *)rw_interp_sub_create(interp, rw_hanim_id_to_index(interp, 1095), interp->flags, 36);
        if (anim->upper_mode & 0x110) {
            anim_upper_bind(anim);
            if (!anim->upper_playing)
                anim->upper_mode &= ~0x110u;
            anim->upper_frame = 1;
            return;
        }
        if (interp == rec->live && !(anim->mode & 0x30)) {
            anim_upper_reset(anim);
            anim_hierarchy(anim);
        }
        clip = anim_clip_find(anim->group, anim->upper_clip, (ClipRecord **)&anim->upper_record);
        if (!clip) {
            anim->upper_playing = 0;
        } else {
            rw_interp_set_anim(rec->upper, clip);
            RtAnimInterpolatorSetAnimLoopCallBack(rec->upper, (void *)anim_upper_loop_cb, anim);
            if (anim->upper_mode & 0x40) {
                t = (float)((ClipRecord *)anim->upper_record)->loop_frame * FRAME_TIME;
                RtAnimInterpolatorSetCurrentTime(rec->upper, t);
                anim->upper_mode &= ~0x40u;
            }
            anim->upper_playing = 1;
        }
    }
    anim->upper_frame = (unsigned int)(t / FRAME_TIME);
}
