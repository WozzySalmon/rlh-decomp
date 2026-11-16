/* ring_buffer_read_span 0x1cfba8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The stored bytes as one span: sets *out to the read position (write_pos - used, modulo size) and returns the
 * stored count; returns 0 and leaves *out alone when empty (verified). */
#include "ring_buffer.h"

int ring_buffer_read_span(RingBuffer *ring, char **out)
{
    int used = ring->used;

    if (used)
        *out = ring->data + (ring->write_pos - used + ring->size) % ring->size;
    return used;
}
