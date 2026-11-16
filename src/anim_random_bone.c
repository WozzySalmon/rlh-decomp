/* anim_random_bone 0x19cf20: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A random node of the model's skin hierarchy: returns its frame (0 when there is no hierarchy; verified). */
#include "anim_frames.h"
#include "anim_hierarchy_types.h"
#include "rand.h"

void *anim_random_bone(AnimState *anim)
{
    Hierarchy *h;

    anim_find_done = 0;
    anim_find_current = 0;
    h = anim_hierarchy(anim);
    if (h) {
        int index = rand_index(h->node_count - 1);

        anim_find_current = HIERARCHY_NODE_FRAME(h, index);
    }
    return anim_find_current;
}
