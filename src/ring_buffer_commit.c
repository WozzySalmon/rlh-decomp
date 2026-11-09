/* ring_buffer_commit 0x1cfb60: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Counts up to `count` bytes (no more than are free) as written: used grows and the write position advances modulo size (verified). The write position is stored before the used count, which is what puts size in a3 and used in t0 and moves the divide-by-zero check up after the loads (verified). */
#include "ring_buffer.h"

void ring_buffer_commit(RingBuffer *ring, int count)
{
    int size = ring->size;
    int used = ring->used;
    int pos = ring->write_pos;
    int n;

    n = size - used;
    if (count < n)
        n = count;
    ring->write_pos = (pos + n) % size;
    ring->used = used + n;
}
