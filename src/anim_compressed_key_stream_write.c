/* anim_compressed_key_stream_write 0x1d2cd8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Takes the animation first, then the stream (the reverse of stream_read; verified). Writes the animation's
 * compressed keys to a RenderWare stream: per key the time (swapped word), seven 16-bit values and the
 * previous-key pointer as an index (0 for none); 1 on success, 0 on the first failure (verified from the words;
 * the names are inferred). */
#include "animkey.h"
#include "renderware.h"

int anim_compressed_key_stream_write(CompressedKeyAnim *anim, void *stream)
{
    CompressedKey *keys;
    CompressedKey *key;
    CompressedKey *prev;
    int i;
    int index;

    keys = anim->keys;
    for (i = 0; i < anim->count; i++) {
        key = &keys[i];
        if (!rw_stream_write_words_swapped(stream, &key->time, 4))
            return 0;
        if (!rw_stream_write_data(stream, &key->quat[0], 2))
            return 0;
        if (!rw_stream_write_data(stream, &key->quat[1], 2))
            return 0;
        if (!rw_stream_write_data(stream, &key->quat[2], 2))
            return 0;
        if (!rw_stream_write_data(stream, &key->quat[3], 2))
            return 0;
        if (!rw_stream_write_data(stream, &key->trans[0], 2))
            return 0;
        if (!rw_stream_write_data(stream, &key->trans[1], 2))
            return 0;
        if (!rw_stream_write_data(stream, &key->trans[2], 2))
            return 0;
        prev = *(CompressedKey **)key;
        if (prev == 0)
            index = 0;
        else
            index = prev - keys;
        if (!rw_stream_write_raw(stream, &index, 4))
            return 0;
    }
    return 1;
}
