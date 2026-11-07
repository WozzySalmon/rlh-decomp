/* anim_hierarchy_record_find 0x19a868: the record of the 128-record table (5 words) that holds `handle` in word 1, 2, 0 or (when non-zero) 3, or 0. */
#include "anim_hierarchy_types.h"

HierarchyRecord *anim_hierarchy_record_find(Hierarchy *handle)
{
    int i;

    for (i = 0; i < 128; i++) {
        int *r = anim_hierarchy_records[i];

        if (r[1] == (int)handle || r[2] == (int)handle || r[0] == (int)handle)
            return (HierarchyRecord *)r;
        if (r[3] != 0 && r[3] == (int)handle)
            return (HierarchyRecord *)r;
    }
    return 0;
}
