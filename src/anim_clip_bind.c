/* anim_clip_bind 0x19be90: byte for byte the original's (match_check.py: MATCH, 2026-11-12, three separate locals
 * for the mode word (the first and third blocks' in $4, the crossfade-bind one in $5) and the clip arms in the
 * original's order).
 * Binds the record's clip (+0x10) to its
 * interpolator and sets the start time by the mode: a crossfade from the
 * playing clip, or a fresh start at 0, the end, the loop frame, the
 * frame counter or the last frame. The frame counter then counts from
 * the start time. */
#include "anim_hierarchy_types.h"
#include "anim.h"


void anim_clip_bind(AnimState *anim)
{
    unsigned int mode = anim->mode;
    unsigned int bind;
    unsigned int flags;
    Hierarchy *interp;
    HierarchyRecord *rec;
    Hierarchy *base;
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
    bind = anim->mode;
    if (bind & ANIM_CROSSFADE_BIND) {
        anim->mode = bind & ~ANIM_CROSSFADE;
        anim_crossfade_bind(anim);
        anim->frame = 0;
        return;
    }
    anim_bind_instance = anim->instance;
    interp = anim->interp;
    anim->mode = bind & ~ANIM_CROSSFADE;
    if (anim->instance)
        interp = anim_hierarchy(anim);
    if (!interp)
        return;
    rec = anim_hierarchy_record_find(interp);
    if (interp == rec->live) {
        if (!(anim->upper_mode & 0x110))
            anim_hierarchy_reset(anim);
        interp = rec->base;
    }
    clip = anim_clip_find(anim->group, anim->clip, &anim->record);
    if (clip) {
        rw_interp_set_anim(interp, clip);
        t = 0.0f;
        RtAnimInterpolatorSetAnimLoopCallBack(interp, (void *)anim_clip_end, anim);
        flags = anim->mode;
        if (flags & ANIM_FROM_END)
            t = interp->anim->duration;
        if (flags & ANIM_FROM_LOOP)
            t = (float)anim->record->loop_frame * FRAME_TIME;
        if (flags & ANIM_FROM_FRAME)
            t = (float)anim->frame * FRAME_TIME;
        if (flags & ANIM_FROM_LAST)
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
    } else {
        anim->frame = 0;
        anim->playing = 0;
    }
    anim->mode &= ~(ANIM_FROM_LOOP | ANIM_FROM_FRAME);
}
