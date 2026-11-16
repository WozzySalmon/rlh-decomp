/* stream_buffer_alloc_default 0x1d9538: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * When the argument is nonzero: rebuilds the render layers and makes a 0x1f4000-byte stream buffer in layer 1
 * (allocated, kept in stream_read.buffer and freed at once) (verified from the words; roles inferred). The
 * level_data.h prototype says it returns int; the words end in a tail call of mem_layer_pop, so the result is
 * whatever that leaves (the file ends without a return to get the tail call) (verified from the words). */
#include "stream.h"
#include "level_data.h"
#include "mem.h"


int stream_buffer_alloc_default(int size)
{
    char *buffer;

    if (size) {
        render_layers_rebuild();
        mem_layer_push(1, 0);
        stream_read_length = 0x1f4000;
        buffer = mem_alloc_tracked(0x1f4000);
        stream_read.buffer = buffer;
        mem_free_tracked(buffer);
        mem_layer_pop(1);
    }
}
