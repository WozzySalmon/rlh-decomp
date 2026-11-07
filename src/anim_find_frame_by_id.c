/* anim_find_frame_by_id 0x19cf88: looks up the model's frame with `id`: ids below 1000 by walking the clump's frames with anim_find_frame_cb (the result is the last frame visited when the search finished, else 0), ids of 1000 and up by the skin hierarchy's node index. Returns the frame or 0. */
#include "anim_frames.h"

void *anim_hierarchy(AnimState *anim);                                        /* 0x19b028 */
int rw_hanim_id_to_index(void *hierarchy, int id);                            /* 0x2169c0 */
void RpClumpForAllAtomics(void *clump, void *callback, void *data);           /* 0x21d230 */
void RwFrameForAllChildren(void *frame, void *callback, void *data);         /* 0x2433f8 */
void anim_find_frame_cb(void);                                                /* 0x19c8e8 */
void anim_find_skin_global_cb(void);                                          /* 0x19a8d8 */

/* A hierarchy: its node array is at +0x30, 16 bytes a node, the frame at node +0xc (verified use). */
typedef struct HierarchyNode { char unknown_00[0x0c]; void *frame; } HierarchyNode;
typedef struct Hierarchy { char unknown_00[0x30]; HierarchyNode *nodes; } Hierarchy;

void *anim_find_frame_by_id(AnimState *anim, int id)
{
    int search = id;      /* the frame search's data: the id wanted (anim_find_frame_cb) */
    Hierarchy *h;

    anim_find_done = 0;
    anim_find_current = 0;
    if (!anim || !anim->clump)
        return 0;
    if (id < 1000) {
        RwFrameForAllChildren(*(void **)((char *)anim->clump + 4), (void *)anim_find_frame_cb, &search);
        if (!anim_find_done)
            anim_find_current = 0;
    } else {
        h = anim->interp;
        anim_bind_instance = anim->instance;
        if (!anim->instance) {
            RpClumpForAllAtomics(anim->clump, (void *)anim_find_skin_global_cb, 0);
            if (!anim_bind_instance) {
                if (!h)
                    return anim_find_current;
            } else {
                h = anim_hierarchy(anim);
            }
        } else {
            h = anim_hierarchy(anim);
        }
        if (h) {
            int index = rw_hanim_id_to_index(h, id);

            if (index != -1)
                anim_find_current = h->nodes[index].frame;
        }
    }
    return anim_find_current;
}
