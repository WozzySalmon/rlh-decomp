/* anim_clip_bind 0x19be90: binds the record's clip (+0x10) to its
 * interpolator and sets the start time by the mode: a crossfade from the
 * playing clip, or a fresh start at 0, the end, the loop frame, the
 * frame counter or the last frame. The frame counter then counts from
 * the start time. */
#include "anim.h"

/* RenderWare's interpolator: its +8 is the animation, whose +0xc is the
 * duration (inferred: RtAnimAnimation's layout). */
typedef struct Animation { char unknown_00[0x0c]; float duration; } Animation;
typedef struct Interp { char unknown_00[0x08]; Animation *anim; } Interp;

void anim_crossfade_start(AnimState *anim);
void anim_crossfade_bind(AnimState *anim);
Interp *anim_hierarchy(AnimState *anim);
Interp **anim_hierarchy_record_find(Interp *interp);
void anim_hierarchy_reset(AnimState *anim);
void *anim_clip_find(int group, int clip, ClipRecord **record);
void rw_interp_set_anim(Interp *interp, void *animation);
void RtAnimInterpolatorSetAnimLoopCallBack(Interp *interp, void *callback, void *data);
void RtAnimInterpolatorSetCurrentTime(Interp *interp, float time);
void rw_interp_copy_keyframe_data(Interp *to, Interp *from);
int anim_root_sample(AnimState *anim);
void anim_clip_end(void);

void anim_clip_bind(AnimState *anim)
{
    unsigned int mode = anim->mode;
    Interp *interp, **rec;
    Interp *base;
    void *clip;
    float t;

    anim->mode = mode & ~ANIM_BOUND;
    if (anim->playing && (mode & ANIM_CROSSFADE)) {
        anim_crossfade_start(anim);
        if (!anim->playing)
            anim->mode &= ~ANIM_CROSSFADE;
        anim->frame = 1;
        return;
    }
    mode = anim->mode;
    if (mode & ANIM_CROSSFADE_BIND) {
        anim->mode = mode & ~ANIM_CROSSFADE;
        anim_crossfade_bind(anim);
        anim->frame = 0;
        return;
    }
    anim_bind_instance = anim->instance;
    interp = anim->interp;
    anim->mode = mode & ~ANIM_CROSSFADE;
    if (anim->instance)
        interp = anim_hierarchy(anim);
    if (!interp)
        return;
    rec = anim_hierarchy_record_find(interp);
    if (interp == rec[0]) {
        if (!(anim->upper_mode & 0x110))
            anim_hierarchy_reset(anim);
        interp = rec[1];
    }
    clip = anim_clip_find(anim->group, anim->clip, &anim->record);
    if (!clip) {
        anim->frame = 0;
        anim->playing = 0;
    } else {
        rw_interp_set_anim(interp, clip);
        t = 0.0f;
        RtAnimInterpolatorSetAnimLoopCallBack(interp, (void *)anim_clip_end, anim);
        mode = anim->mode;
        if (mode & ANIM_FROM_END)
            t = interp->anim->duration;
        if (mode & ANIM_FROM_LOOP)
            t = (float)anim->record->loop_frame * FRAME_TIME;
        if (mode & ANIM_FROM_FRAME)
            t = (float)anim->frame * FRAME_TIME;
        if (mode & ANIM_FROM_LAST)
            t = interp->anim->duration - FRAME_TIME;
        if (0.0f < t)
            RtAnimInterpolatorSetCurrentTime(interp, t);
        if (anim->root_frame) {
            base = anim_hierarchy(anim);
            if (base)
                rw_interp_copy_keyframe_data(base, interp);
            anim_root_sample(anim);
        }
        anim->frame = (unsigned int)(t / FRAME_TIME);
        anim->playing = 1;
    }
    anim->mode &= ~(ANIM_FROM_LOOP | ANIM_FROM_FRAME);
}
