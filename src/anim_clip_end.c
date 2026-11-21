/* anim_clip_end 0x19ac50: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since
 * RtAnimInterpolatorSetCurrentTime is declared with RenderWare's RwBool result, which puts the root-frame test in
 * v1).
 * The lower clip's loop callback (registered by anim_clip_bind). Marks the record bound (mode bit 0x200); a
 * play-once clip (bit 2) stops; a looping one restarts at the record's loop frame (the frame counter takes it, the
 * interpolator goes to that frame minus one, or to 0 past the end), stepping root motion once; with no loop frame
 * the root position is zeroed. Returns the interpolator.
 * The 0x40 test's v1 and the first call's argument need RtAnimInterpolatorSetCurrentTime to return a value; see
 * the header change proposed in research/matching-run/pass2/results/251.md. */
#include "anim_hierarchy.h"

void *anim_clip_end(void *interp_arg, AnimState *anim)
{
    RwV3d *root;
    unsigned int loop;
    float t;

    if (anim) {
        anim_hierarchy_record_find(interp_arg);   /* result unused (verified: the call is made) */
        anim->mode |= 0x200;
        if (anim->mode & ANIM_FRAME_LIMIT) {
            anim->playing = 0;
            return interp_arg;
        }
        loop = anim->record->loop_frame;
        anim->frame = loop;
        if (loop) {
            t = (float)(loop - 1) * FRAME_TIME;
            if (((Hierarchy *)interp_arg)->anim->duration < t)
                t = 0.0f;
            RtAnimInterpolatorSetCurrentTime(interp_arg, t);
            /* the original holds this test in $3 (verified from the disassembly) */
            {
                void *root_frame;
                root_frame = anim->root_frame;
                if (root_frame) {
                    anim_root_sample(anim);
                    RtAnimInterpolatorAddAnimTime(interp_arg, anim->rate * FRAME_TIME);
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
    }
    return interp_arg;
}
