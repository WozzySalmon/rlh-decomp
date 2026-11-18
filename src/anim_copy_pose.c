/* anim_copy_pose 0x1c18a8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the clip store written
 * through a pointer view, so it no longer shares the mode store's alias set).
 * Copies the playing clip's mode, clip id and frame counter from one animation (from) to another of the same model group (to), then rebinds the clip on `to` and sets its interpolator's time to frame x 1/30. Returns 1 when it did and 0 when either is null or the groups differ (inferred from the words). */
#include "ammo.h"
#include "anim_hierarchy_types.h"

int anim_copy_pose(void *from_, void *to_)
{
    AnimState *from = from_;
    AnimState *to = to_;
    Hierarchy *interp;
    float time;
    unsigned int frame;
    unsigned int mode;
    int clip;

    if (!from || !to || from->group != to->group)
        return 0;
    /* Through named locals: the original's loads and stores come out mode
     * load, clip load, mode store, clip store (verified: the words). */
    mode = from->mode;
    clip = from->clip;
    to->mode = mode;
    /* The clip word stored through a pointer view: as an int store it shares
     * its alias set with the mode store above, so sched1 saw the two as one
     * memory chain and pushed this store past the frame load; pointer-typed it
     * is independent of that store and lands in the original's slot (the value
     * is the clip id, bit for bit; batch 160). */
    *(void **)&to->clip = (void *)clip;
    frame = from->frame;
    to->frame = frame;
    interp = to->interp;
    time = frame * FRAME_TIME;
    anim_clip_bind(to);
    RtAnimInterpolatorSetCurrentTime(interp, time);
    return 1;
}
