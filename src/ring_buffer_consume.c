/* ring_buffer_consume 0x1cfbf0: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 9 words, original 9; the
 * original copies the old count to a2 and tests count < used (movn), ours tests the other way (movz) in other
 * registers; 2026-11-20: was a forced match, its two register pins dropped by the owner's rule
 * of 2026-11-19; a used copy and a min local are further off).
 * Counts up to `count` stored bytes as read: used shrinks by the smaller of the two (verified). */
#include "ring_buffer.h"

void ring_buffer_consume(RingBuffer *ring, int count)
{
    if (count > ring->used)
        count = ring->used;
    ring->used -= count;
}
