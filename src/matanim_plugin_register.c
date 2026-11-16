/* matanim_plugin_register 0x150200: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * registers the material plugin (4 bytes of data per material, id 0x31489fc, with the constructor and destructor
 * that follow matanim_stream_read_bytes and no copy) and keeps the offset it gets, which it also returns (verified
 * from the words: the value is stored from a copy and left in v0). */
#include "matanim.h"

OWN(0x40f928, int matanim_plugin_offset);   /* where the slot index sits in a material (verified) */

int matanim_plugin_register(void)
{
    return matanim_plugin_offset = RpMaterialRegisterPlugin(4, 0x31489fc, matanim_slot_construct, matanim_slot_destruct, 0);
}
