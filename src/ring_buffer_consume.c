/* ring_buffer_consume 0x1cfbf0: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since
 * it returns the count it took, as the original leaves it in v0; the one caller ignores it).
 * Counts up to `count` stored bytes as read: used shrinks by the smaller of the two (verified). */
#include "ring_buffer.h"

int ring_buffer_consume(RingBuffer *ring, int count)
{
    int n = ring->used;

    if (count < n)
        n = count;
    ring->used -= n;
    return n;
}
