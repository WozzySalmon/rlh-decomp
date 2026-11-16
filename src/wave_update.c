/* wave_update 0x186440: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the unlink value is
 * a second local set from next before the speed is added, and the free-list link stores are written next=free,
 * free=ring, prev=0).
 * Advances each active shockwave ring by its speed and moves rings past 1.0 to the free list. */
#include "bolt.h"

void wave_update(void)
{
    WaveRing *ring;
    WaveRing *next;

    for (ring = wave_system.active; ring != 0; ring = next) {
        WaveRing *after;     /* the ring that follows it after the unlink: the original
                              * keeps the saved next in one register and this one in another */

        next = ring->next;
        after = next;
        ring->progress = ring->progress + ring->speed;
        if (1.0f < ring->progress) {
            if (next != 0) {
                next->prev = ring->prev;
                after = ring->next;
            }
            if (ring->prev != 0)
                ring->prev->next = after;
            else
                wave_system.active = after;
            ring->next = wave_system.free;
            wave_system.free = ring;
            ring->prev = 0;
        }
    }
}
