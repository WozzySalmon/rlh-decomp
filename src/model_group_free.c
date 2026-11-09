/* model_group_free 0x1c09f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees a loaded model group (the index into the model records) when it has a clump and the word at record +0x58 (open: ModelRecord.unknown_58, read through a cast; not user_count at +0x5c) is 0:
 * frees the group's animation set, destroys the clump, clears it and takes one from the count of loaded groups
 * (inferred from the words; the count's role is verified by model_group_load adding one). */
#include "level.h"
#include "anim.h"
#include "renderware.h"

OWN(0x410508, int model_groups_loaded);   /* loaded model groups (verified: model_group_load adds 1, model_group_free takes 1) */

void model_group_free(int model)
{
    ModelRecord *record = &model_records[model];
    void *clump = record->clump;

    if (clump) {
        if (*(int *)((char *)record + 0x58) == 0) {
            clip_table_free_group(model);
            RpClumpDestroy(clump);
            record->clump = 0;
            model_groups_loaded--;
        }
    }
}
