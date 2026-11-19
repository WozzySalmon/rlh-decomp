/* model_groups_free_all 0x1c0a60: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees every loaded model group, from index 773 down to 0 (774 of them), through model_group_free: it tests each group's clump first (verified from the words).
 * The export's range also holds frameanim_take_first (0x1c0ac8), written below. */
#include "level.h"
#include "anim.h"

void model_groups_free_all(void)
{
    int i;

    for (i = 773; i != -1; i--) {
        if (model_records[i].clump)
            model_group_free(i);
    }
}

/* frameanim_take_first 0x1c0ac8 (no export entry: the export folds it into model_groups_free_all's range, so it
 * is written here, right after it, and compared as part of it). The callback anim_update hands
 * rw_frameanim_for_each_animation: keeps the first animation in *out and stops the walk (returns 0) (verified
 * from the words). */
void *frameanim_take_first(void *animation, void *flag, void **out)
{
    *out = animation;
    return 0;
}
