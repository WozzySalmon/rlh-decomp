/* ring_buffer_commit 0x1cfb60: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 17 words, original 17; the original loads the size before the used count and schedules the divide-by-zero check right after the loads). Counts up to `count` bytes (no more than are free) as written: used grows and the write position advances modulo size (verified). */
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
    ring->used = used + n;
    ring->write_pos = (pos + n) % size;
}
