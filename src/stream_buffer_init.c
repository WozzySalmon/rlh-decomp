/* stream_buffer_init 0x1d9440: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Makes the stream read buffer: with stream_buffer_per_level set, in layer 1 (allocated, kept in
 * stream_read.buffer and freed at once), else in layer 5, 64-aligned; then installs stream_source_callback as the
 * sound system's stream source (verified from the words; roles inferred). */
#include "stream.h"
#include "mem.h"
#include "sound.h"

OWN(0x410750, int stream_read_length);   /* stream.h names it */

void stream_buffer_init(void)
{
    if (stream_buffer_per_level) {
        mem_layer_push(1, 0);
        mem_free_tracked(stream_read.buffer = mem_alloc_tracked(stream_read_length));
        mem_layer_pop(1);
    } else {
        mem_layer_push(5, 0);
        stream_read.buffer = mem_alloc_aligned_tracked(64, stream_read_length);
        mem_layer_pop(5);
    }
    sound_set_stream_source((void *)stream_source_callback);
}
