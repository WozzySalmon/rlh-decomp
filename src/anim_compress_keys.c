/* anim_compress_keys 0x1d2ff0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * A compressed copy of a loaded animation: a new animation of scheme 2 (24-byte keys, in memory layer 10) with the
 * same key count, flags and duration, in which each key's time and previous-key link are copied, its rotation is
 * packed to 16 bits (x16384) and its translation to 16 bits (x1024); the previous-key pointer is turned into the
 * same index in the new array, and is 0 when the index is below 0 or above the count. Returns the new animation
 * (verified from the words; the roles are inferred). The loop's bound and the index test read the source
 * animation's count from memory each time (verified: the original's loop keeps a copy of it that it refreshes,
 * which only a memory read in the loop makes). The source and destination key pointers are taken in that order (in
 * the other order the two pointer copies before the loop come out swapped). */
#include "animkey.h"
#include "mem.h"
#include "model_name.h"

OWN(0x410688, int name_plugin_offset);   /* as the name plugin's other files own it (model_name.h) */

void *anim_compress_keys(void *animation)
{
    CompressedKeyAnim *source = (CompressedKeyAnim *)animation;
    CompressedKeyAnim *result;
    AnimSourceKey *in_keys;
    CompressedKey *out_keys;
    AnimSourceKey *in;
    CompressedKey *out;
    int i, index;

    mem_layer_push(10, 0);
    in_keys = (AnimSourceKey *)source->keys;
    result = (CompressedKeyAnim *)RtAnimAnimationCreate(2, source->count, source->flags, source->duration);
    out_keys = result->keys;
    for (i = 0; i < source->count; i++) {
        in = &in_keys[i];
        out = &out_keys[i];
        out->quat[0] = (short)(in->quat[0] * 16384.0f);
        out->quat[1] = (short)(in->quat[1] * 16384.0f);
        out->quat[2] = (short)(in->quat[2] * 16384.0f);
        out->quat[3] = (short)(in->quat[3] * 16384.0f);
        out->trans[0] = (short)(in->trans[0] * 1024.0f);
        out->trans[1] = (short)(in->trans[1] * 1024.0f);
        out->trans[2] = (short)(in->trans[2] * 1024.0f);
        out->time = in->time;
        index = in->prev - in_keys;
        if (index < 0 || index > source->count)
            out->prev = 0;
        else
            out->prev = out_keys + index;
    }
    mem_layer_pop(10);
    return result;
}

/* model_name_plugin_construct 0x1d3168 (no export entry: the export folds it into anim_compress_keys's range, so
 * it is written here, right after it, and compared as part of it). The name plugin's constructor
 * (model_name_plugin_register passes it): when the plugin has its offset (above 0), clears the material's name
 * pointer; returns the material (verified from the words). */
void *model_name_plugin_construct(void *object)
{
    if (name_plugin_offset > 0)
        ((ModelNameData *)((char *)object + name_plugin_offset))->name = 0;
    return object;
}
