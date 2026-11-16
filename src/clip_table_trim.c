/* clip_table_trim 0x19bd60: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * recomputes clip_table_last: scans the clip registry back from entry 511 for the last
 * entry whose key is set and stores its index (-1 when none; verified from the words). */
#include "anim.h"

void clip_table_trim(void)
{
    int i;

    for (i = 511; i >= 0 && anim_clip_registry[i].key == 0; i--)
        ;
    clip_table_last = i;
}
