/* anim_has_joint 0x19cae8: whether the model has a joint or frame with `id`: ids of 1000 and up are looked up in the hierarchy (a hit returns 1), else (or on a miss) the clump's frames are walked with the frame search (anim_find_frame_cb) and its done flag is returned. */
#include "anim_frames.h"

void *anim_hierarchy(AnimState *anim);                                  /* 0x19b028 */
int rw_hanim_id_to_index(void *interp, int id);                         /* 0x2169c0 */
void RwFrameForAllChildren(void *frame, void *callback, void *data);   /* 0x2433f8 */
void anim_find_frame_cb(void);                                          /* 0x19c8e8 */

int anim_has_joint(AnimState *anim, int id)
{
    int search = id;      /* the frame search's data: the id wanted (anim_find_frame_cb) */

    if (id >= 1000) {
        void *interp = anim->interp;

        anim_bind_instance = anim->instance;
        if (anim->instance)
            interp = anim_hierarchy(anim);
        /* open: with no hierarchy the original compares the caller's s1 with -1; this takes "found". */
        if (anim->instance || interp) {
            if (!interp || rw_hanim_id_to_index(interp, id) != -1)
                return 1;
        }
    }
    anim_find_done = 0;
    RwFrameForAllChildren(*(void **)((char *)anim->clump + 4), (void *)anim_find_frame_cb, &search);
    return anim_find_done;
}
