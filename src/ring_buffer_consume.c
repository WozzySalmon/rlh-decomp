/* ring_buffer_consume 0x1cfbf0: Counts up to `count` stored bytes as read: used shrinks by the smaller of the two
 * (verified).
 * Written this way to match: it returns the count it took, as the original leaves it in v0; the one caller ignores
 * it. */
#include "ring_buffer.h"

int ring_buffer_consume(RingBuffer *ring, int count)
{
    int n = ring->used;

    if (count < n)
        n = count;
    ring->used -= n;
    return n;
}
