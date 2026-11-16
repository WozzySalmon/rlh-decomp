/* anim_has_joint 0x19cae8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the instance
 * test is the if whose else is the anim_hierarchy call (its then arm holds the no-hierarchy break) and the index
 * is written only when a hierarchy exists).
 * Whether the model has a joint or frame with `id`: ids of 1000 and up are looked up in the hierarchy (a hit
 * returns 1), else (or on a miss) the clump's frames are walked with the frame search (anim_find_frame_cb) and its
 * done flag is returned. */
#include "anim_frames.h"
#include "anim_hierarchy_types.h"
#include "renderware.h"


int anim_has_joint(AnimState *anim, int id)
{
    int search = id;      /* the frame search's data: the id wanted (anim_find_frame_cb) */
    Hierarchy *interp;
    int index;            /* open: written only when the model has a hierarchy; with none, the
                           * compare below reads the register the caller left its value in */

    if (id >= 1000) {
        /* look the id up only in a hierarchy: the no-hierarchy path breaks out */
        do {
            interp = anim->interp;
            anim_bind_instance = anim->instance;
            /* open: with no hierarchy the original compares the caller's s1 with -1
             * (its index below is then never written); this keeps the same shape. */
            if (anim->instance == 0) {
                if (interp == 0)
                    break;
            } else {
                interp = anim_hierarchy(anim);
            }
            if (interp)
                index = rw_hanim_id_to_index(interp, search);
            if (index != -1)
                return 1;
        } while (0);
    }
    anim_find_done = 0;
    RwFrameForAllChildren(*(void **)((char *)anim->clump + 4), (void *)anim_find_frame_cb, &search);
    return anim_find_done;
}
