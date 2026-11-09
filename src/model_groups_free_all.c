/* model_groups_free_all 0x1c0a60: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees every loaded model group, from index 773 down to 0 (774 of them), through model_group_free: it tests each group's clump first (verified from the words).
 * The export's range also holds frameanim_take_first at 0x1c0ac8 (stores a0 in *a2, returns 0; not written here). */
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
