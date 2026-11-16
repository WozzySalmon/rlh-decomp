/* anim_upper_loop_cb 0x19ad88: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the find
 * call passes no argument (a0 still holds the interpolator) and drops its pointer result, as the original's jal
 * does).
 * The upper clip's loop callback. Marks the upper mode bound (0x200); a play-once clip (bit 2) stops; a looping
 * one restarts at the record's loop frame (counter and interpolator time). Returns the interpolator. */
#include "anim_hierarchy.h"

/* The original's call passes nothing and drops the result: a0 still holds the interpolator from the callback's
 * entry (verified from its words: the jal sets no argument, its delay slot is a nop, and the value it finds is
 * the original's interpolator - the header's parameter form needs a move the original hasn't got). */
#define record_find_no_arg ((HierarchyRecord *(*)(void))anim_hierarchy_record_find)

void *anim_upper_loop_cb(void *interp_arg, AnimState *anim)
{
    Hierarchy *interp = interp_arg;
    unsigned int loop;

    if (!anim)
        return interp;
    record_find_no_arg();
    anim->upper_mode |= 0x200;
    if (anim->upper_mode & ANIM_FRAME_LIMIT) {
        anim->upper_playing = 0;
        return interp;
    }
    loop = ((ClipRecord *)anim->upper_record)->loop_frame;
    anim->upper_frame = loop;
    if (loop)
        RtAnimInterpolatorSetCurrentTime(interp, (float)loop * FRAME_TIME);
    return interp;
}
