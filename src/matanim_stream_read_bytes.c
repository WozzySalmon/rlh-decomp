/* matanim_stream_read_bytes 0x150168: UNCHECKED (match_check.py: NO MATCH, 1 word differs, ours 38 words, original
 * 38; in matanim_slot_destruct the slot address's addu takes its operands in the other order (ours offset + base,
 * the original base + offset); the other address forms tried are further off; 2026-11-20: was a forced match, its
 * empty asm dropped by the owner's rule of 2026-11-19).
 * Copies count bytes from the matanim data at the current read offset and advances the offset. */
#include "matanim.h"
#include "save.h"

OWN(0x40f928, int matanim_plugin_offset);

void matanim_stream_read_bytes(void *dst, void *stream, int count)
{
    memcpy(dst, (char *)stream + matanim_stream_offset, count);
    matanim_stream_offset += count;
}

/* The next two routines have no export entry: the export folds them into matanim_stream_read_bytes' range, so
 * they are written here, in the original's order (verified from the words). */

/* matanim_slot_construct 0x1501b0: the material plugin's constructor: sets the material's slot index to -1
 * (none) when the plugin is registered. */
void *matanim_slot_construct(void *material)
{
    if (matanim_plugin_offset > 0)
        *(int *)((char *)material + matanim_plugin_offset) = -1;
    return material;
}

/* matanim_slot_destruct 0x1501d0: its destructor: marks the material's slot unused, if it has one. */
void *matanim_slot_destruct(void *material)
{
    if (matanim_plugin_offset > 0) {
        int index = *(int *)((char *)material + matanim_plugin_offset);

        if (index >= 0) {   /* the slot's used halfword, from the record's base (MatanimRecord.slots is at +4) */
            char *base = (char *)MATANIM_RECORD;

            base += index * sizeof(MatanimSlot);
            *(short *)(base + 4) = 0;
        }
    }
    return material;
}
