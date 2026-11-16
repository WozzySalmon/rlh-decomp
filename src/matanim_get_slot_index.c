/* matanim_get_slot_index 0x150240: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * the material's slot index from the plugin data, -1 when the plugin is not registered (offset not above 0)
 * (verified from the words). */
#include "matanim.h"

OWN(0x40f928, int matanim_plugin_offset);

int matanim_get_slot_index(void *material)
{
    if (matanim_plugin_offset > 0)
        return *(int *)((char *)material + matanim_plugin_offset);
    return -1;
}
