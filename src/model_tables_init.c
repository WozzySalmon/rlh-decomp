/* model_tables_init 0x1be4f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * clears the loaded-group count and the model record table (0x24480 bytes at 0x3650c0), and clears the clip table
 * with render layer 10 current (inferred from the words). The export's range also holds the RpClumpForAllAtomics
 * callback at 0x1be540 (model_morph_targets_cb, six words; not written here). */
#include "model.h"
#include "mem.h"
#include "anim.h"
#include "system.h"

OWN(0x410508, int model_groups_loaded);   /* loaded model groups (verified: model_group_load adds 1, model_group_free takes 1) */

void model_tables_init(void)
{
    model_groups_loaded = 0;
    memset(model_records, 0, 0x24480);
    mem_layer_push(10, 0);
    clip_table_clear();
    mem_layer_pop(10);
}

/* model_morph_targets_cb 0x1be540 (no export entry: in model_tables_init's range): RpClumpForAllAtomics
 * callback: keeps in *max the largest morph-target count (the geometry's +0x18) seen; returns the atomic
 * (verified from the words). */
void *model_morph_targets_cb(void *atomic, int *max)
{
    int n = *(int *)((char *)((RpAtomic *)atomic)->geometry + 0x18);

    if (*max < n)
        *max = n;
    return atomic;
}
