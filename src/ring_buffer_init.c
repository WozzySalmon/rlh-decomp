/* ring_buffer_init 0x1cfb10: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Empties the ring and sets its size to 0x50000 (verified). */
#include "ring_buffer.h"

void ring_buffer_init(RingBuffer *ring)
{
    ring->size = 0x50000;
    ring->write_pos = 0;
    ring->used = 0;
}
