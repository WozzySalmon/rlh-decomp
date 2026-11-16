/* ring_buffer_write_span 0x1cfb30: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The free bytes after the write position as one span: sets *out to the write position and returns size - used;
 * with a full ring it returns 0 and leaves *out alone (verified; it does not split at the wrap, inferred). */
#include "ring_buffer.h"

int ring_buffer_write_span(RingBuffer *ring, char **out)
{
    int free = ring->size - ring->used;

    if (free != 0)
        *out = ring->data + ring->write_pos;
    return free;
}
