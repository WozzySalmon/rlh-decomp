/* anim_clip_end 0x19ac50: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 78 words, original 78; the
 * first call's argument is copied from s1 in its delay slot where the original passes the incoming register and
 * leaves a nop (the 0x40 test's v1 matches once RtAnimInterpolatorSetCurrentTime returns a value,
 * anim_hierarchy_types.h); 2026-11-20: was a forced match, its two register pins dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: pinning the returned handle to $17 keeps the first call's argument in the
 * incoming a0, and &root_pos gives the y/z accesses.
 * The lower clip's loop callback (registered by anim_clip_bind). Marks the record bound (mode bit 0x200); a
 * play-once clip (bit 2) stops; a looping one restarts at the record's loop frame (the frame counter takes it, the
 * interpolator goes to that frame minus one, or to 0 past the end), stepping root motion once; with no loop frame
 * the root position is zeroed. Returns the interpolator. */
#include "anim_hierarchy.h"

void *anim_clip_end(void *interp_arg, AnimState *anim)
{
    /* the original keeps the returned handle in $17 and passes the incoming
     * argument register itself to the first call (no copy in its delay slot);
     * the pin keeps the two apart (verified from the disassembly). */
    Hierarchy *interp = interp_arg;
    RwV3d *root;
    unsigned int loop;
    float t;

    if (!anim)
        return interp;
    anim_hierarchy_record_find(interp_arg);   /* result unused (verified: the call is made) */
    anim->mode |= 0x200;
    if (anim->mode & ANIM_FRAME_LIMIT) {
        anim->playing = 0;
        return interp;
    }
    loop = anim->record->loop_frame;
    anim->frame = loop;
    if (loop) {
        t = (float)(loop - 1) * FRAME_TIME;
        if (interp->anim->duration < t)
            t = 0.0f;
        RtAnimInterpolatorSetCurrentTime(interp, t);
        {
            /* the original holds this test in $3 (verified from the disassembly) */
            int root_frame;
            root_frame = anim->root_frame;
            if (root_frame) {
                anim_root_sample(anim);
                RtAnimInterpolatorAddAnimTime(interp, anim->rate * FRAME_TIME);
            }
        }
    } else if (anim->root_frame) {
        /* the original subtracts the position from itself, and reaches y and
         * z through &root_pos (verified from the disassembly) */
        root = &anim->root_pos;
        root->x = root->x - root->x;
        root->y = root->y - root->y;
        root->z = root->z - root->z;
    }
    return interp;
}
