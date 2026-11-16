/* ring_buffer_consume 0x1cfbf0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the old
 * count is kept in a2 (pinned, a copy made before the compare), the smaller count in v0 (pinned) and the
 * difference is formed in the copy before the store).
 * Counts up to `count` stored bytes as read: used shrinks by the smaller of the two (verified). */
#include "ring_buffer.h"

void ring_buffer_consume(RingBuffer *ring, int count)
{
    register int used asm("$6");     /* nudge: the original keeps the old count in a2 (a copy made before the compare) */
    register int n asm("$2");        /* nudge: and the smaller count in v0, which also holds the address built from the +0x50000 offset */

    n = ring->used;
    used = n;
    if (count < n)
        n = count;
    used -= n;
    ring->used = used;
}
