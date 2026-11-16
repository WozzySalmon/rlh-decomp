/* stream_buffer_size_for_level 0x1d94c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * With stream_buffer_per_level set: grows the size by a tenth, rounds it to ((size >> 11) + 4) * 2048 as
 * stream_read_length, resets the render layers to that size and keeps the result in stream_read.buffer (the words
 * store render_layers_reset's result there); returns the grown size. Returns 0 when the flag is 0 (verified from
 * the words; roles inferred). */
#include "stream.h"
#include "level_data.h"
#include "mem.h"

OWN(0x410750, int stream_read_length);   /* stream.h names it */

int stream_buffer_size_for_level(int size)
{
    unsigned int length;

    if (stream_buffer_per_level) {
        size = size + (unsigned int)size / 10;
        length = (((unsigned int)size >> 11) + 4) << 11;
        stream_read_length = length;
        stream_read.buffer = (char *)render_layers_reset(length);
        return size;
    }
    return 0;
}
