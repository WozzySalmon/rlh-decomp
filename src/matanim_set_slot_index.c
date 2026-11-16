/* matanim_set_slot_index 0x150260: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * stores a slot index in the material's plugin data; 1 on success, 0 when the plugin is not registered (verified
 * from the words). */
#include "matanim.h"

OWN(0x40f928, int matanim_plugin_offset);

int matanim_set_slot_index(void *material, int index)
{
    if (matanim_plugin_offset > 0) {
        *(int *)((char *)material + matanim_plugin_offset) = index;
        return 1;
    }
    return 0;
}
