/* matanim_stream_read_bytes 0x150168: copies count bytes from the matanim data at the current read offset and advances the offset. */
#include "matanim.h"
#include "save.h"

void matanim_stream_read_bytes(void *dst, void *stream, int count)
{
    memcpy(dst, (char *)stream + matanim_stream_offset, count);
    matanim_stream_offset += count;
}
