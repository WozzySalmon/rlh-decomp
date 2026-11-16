/* clip_table_clear 0x19b8f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * clears the animation clip registry (512 entries: the animation and key words), resets
 * clip_table_last to 0, and zeroes the 128 hierarchy records of 5 words (verified from the words; roles inferred). */
#include "anim.h"

void clip_table_clear(void)
{
    int i;

    for (i = 511; i != -1; i--) {
        anim_clip_registry[i].animation = 0;
        anim_clip_registry[i].key = 0;
    }
    clip_table_last = 0;
    for (i = 127; i != -1; i--) {
        anim_hierarchy_records[i][0] = 0;
        anim_hierarchy_records[i][1] = 0;
        anim_hierarchy_records[i][2] = 0;
        anim_hierarchy_records[i][3] = 0;
        anim_hierarchy_records[i][4] = 0;
    }
}
