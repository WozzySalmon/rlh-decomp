/* ring_buffer_consume 0x1cfbf0: UNCHECKED (match_check.py: NO MATCH, 7 words differ, ours 9 words, original 9; registers only: the original keeps the used count's copy in a2 and the high-part constant in v0). Counts up to `count` stored bytes as read: used shrinks by the smaller of the two (verified). */
#include "ring_buffer.h"

void ring_buffer_consume(RingBuffer *ring, int count)
{
    int n = count < ring->used ? count : ring->used;

    ring->used = ring->used - n;
}
