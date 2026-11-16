/* anim_compressed_key_stream_read 0x1d2b48: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Reads an animation's compressed keys from a RenderWare stream: allocates count * 0x18 bytes, then per key the
 * time (swapped word), seven 16-bit values (quat[4], trans[3]) and the previous-key index, which it turns back
 * into a pointer; returns the animation, 0 on failure (verified from the words; the names are inferred). */
#include "animkey.h"
#include "mem.h"
#include "renderware.h"

CompressedKeyAnim *anim_compressed_key_stream_read(void *stream, CompressedKeyAnim *anim)
{
    CompressedKey *keys;
    CompressedKey *key;
    int i;
    int index;

    keys = (CompressedKey *)mem_alloc_tracked(anim->count * 24);
    anim->keys = keys;
    if (keys != 0) {
        for (i = 0; i < anim->count; i++) {
            key = &keys[i];
            if (!rw_stream_read_words_swapped(stream, &key->time, 4))
                return 0;
            if (!rw_stream_read_data_checked(stream, &key->quat[0], 2))
                return 0;
            if (!rw_stream_read_data_checked(stream, &key->quat[1], 2))
                return 0;
            if (!rw_stream_read_data_checked(stream, &key->quat[2], 2))
                return 0;
            if (!rw_stream_read_data_checked(stream, &key->quat[3], 2))
                return 0;
            if (!rw_stream_read_data_checked(stream, &key->trans[0], 2))
                return 0;
            if (!rw_stream_read_data_checked(stream, &key->trans[1], 2))
                return 0;
            if (!rw_stream_read_data_checked(stream, &key->trans[2], 2))
                return 0;
            index = *(CompressedKey **)key - keys;
            if (!rw_stream_read_raw_checked(stream, &index, 4))
                return 0;
            *(CompressedKey **)key = keys + index;
        }
        return anim;
    }
    return 0;
}
