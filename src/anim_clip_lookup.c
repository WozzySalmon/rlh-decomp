/* anim_clip_lookup 0x19de48: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the loop walks
 * the entry pointer (entry = anim_clip_registry assigned after the key call, i++ and entry++ in the for) instead
 * of indexing, which gives the original's caller-saved base and its addiu a0,a0,20 in the loop test's delay slot).
 * Whether the level registered `clip` for the
 * animation set of model group `group`. */
#include "anim.h"

int anim_clip_lookup(int clip, int group)
{
    ClipEntry *entry;
    int key = model_group_anim_set(group) + (clip << 16);
    int i;

    entry = anim_clip_registry;
    for (i = 0; i <= clip_table_last; i++, entry++)
        if (entry->key == key)
            return 1;
    return 0;
}
