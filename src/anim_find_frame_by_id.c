/* anim_find_frame_by_id 0x19cf88: byte for byte the original's (match_check.py: MATCH, 2026-11-12, reusing id for
 * the below-1000 test put the comparison in the argument register, and one anim_hierarchy call shared by both
 * paths (a goto: GCC 2.9 has no cross-jumping)).
 * Looks up the model's frame with `id`: ids below 1000 by walking the clump's frames with anim_find_frame_cb (the
 * result is the last frame visited when the search finished, else 0), ids of 1000 and up by the skin hierarchy's
 * node index. Returns the frame or 0. */
#include "anim_frames.h"
#include "anim_hierarchy_types.h"
#include "renderware.h"

void *anim_find_frame_by_id(AnimState *anim, int id)
{
    FrameSearch search;
    Hierarchy *h;

    anim_find_done = 0;
    search.id = id;
    anim_find_current = 0;
    if (!anim)
        return 0;
    if (!anim->clump)
        return 0;
    /* The original reuses `id` for the test (verified: slt a1,a1,1000, the
     * argument register twice); `id` is dead after it, search.id keeps the
     * id rw_hanim_id_to_index reads. */
    id = id < 1000;
    if (!id) {
        anim_bind_instance = anim->instance;
        h = anim->interp;
        if (!anim_bind_instance) {
            RpClumpForAllAtomics(anim->clump, (void *)anim_find_skin_global_cb, 0);
            if (!anim_bind_instance) {
                if (!h)
                    goto ret;
                /* Both gotos are needed for the match: one anim_hierarchy call serves both paths (GCC 2.9 has no
                 * cross-jumping, so the original shares it with `goto have`), and a plain `return` for the exit
                 * above inverts its branch instead (4 words differ). */
                goto have;
            }
        }
        h = anim_hierarchy(anim);
    have:
        if (h) {
            int index = rw_hanim_id_to_index(h, search.id);

            if (index != -1)
                anim_find_current = HIERARCHY_NODE_FRAME(h, index);
        }
    } else {
        RwFrameForAllChildren(*(void **)((char *)anim->clump + 4), (void *)anim_find_frame_cb, &search);
        if (!anim_find_done)
            anim_find_current = 0;
    }
ret:
    return anim_find_current;
}
