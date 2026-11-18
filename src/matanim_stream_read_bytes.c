/* matanim_stream_read_bytes 0x150168: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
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

            asm("" : "=r"(base) : "0"(base));   /* nudge: the base is added first, as the original's addu has it */
            base += index * sizeof(MatanimSlot);
            *(short *)(base + 4) = 0;
        }
    }
    return material;
}
