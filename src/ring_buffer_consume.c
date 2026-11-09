/* ring_buffer_consume 0x1cfbf0: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 9 words, original 9; the original loads the used count into v0, keeps a copy for the subtraction in a2 and compares in v1; ours has the loaded count in v1, its copy in v0 and the comparison in a2). Counts up to `count` stored bytes as read: used shrinks by the smaller of the two (verified). */
#include "ring_buffer.h"

void ring_buffer_consume(RingBuffer *ring, int count)
{
    int used = ring->used;

    ring->used = used - (used < count ? used : count);
}
