/* anim_copy_pose 0x1c18a8: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 48 words, original 48; the
 * loads at +0x48 and +0x4c are in each other's places: the original loads from->frame first, ours to->interp).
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
    to->clip = clip;
    frame = from->frame;
    to->frame = frame;
    interp = to->interp;
    time = frame * FRAME_TIME;
    anim_clip_bind(to);
    RtAnimInterpolatorSetCurrentTime(interp, time);
    return 1;
}
