/* anim_hierarchy_record_find 0x19a868: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the four
 * tests in one if, with the record named by base plus the byte offset, keep the original's a1 accumulator and one
 * return).
 * The record of the 128-record table (5 words) that holds `handle` in word 1, 2, 0 or (when non-zero) 3, or 0. */
#include "anim_hierarchy_types.h"

HierarchyRecord *anim_hierarchy_record_find(Hierarchy *handle)
{
    int i;

    for (i = 0; i < 128; i++) {
        if (anim_hierarchy_records[i][1] == (int)handle || anim_hierarchy_records[i][2] == (int)handle ||
            anim_hierarchy_records[i][0] == (int)handle ||
            (anim_hierarchy_records[i][3] != 0 && anim_hierarchy_records[i][3] == (int)handle))
            return (HierarchyRecord *)((char *)anim_hierarchy_records + i * sizeof(HierarchyRecord));
    }
    return 0;
}
