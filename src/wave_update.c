/* wave_update 0x186440: advances each active shockwave ring by its speed and moves rings past 1.0 to the free list. */
#include "bolt.h"

void wave_update(void)
{
    WaveRing *ring;
    WaveRing *next;

    for (ring = wave_system.active; ring != 0; ring = next) {
        next = ring->next;
        ring->progress = ring->progress + ring->speed;
        if (1.0f < ring->progress) {
            if (next != 0) {
                next->prev = ring->prev;
                next = ring->next;
            }
            if (ring->prev == 0)
                wave_system.active = next;
            else
                ring->prev->next = next;
            ring->prev = 0;
            ring->next = wave_system.free;
            wave_system.free = ring;
        }
    }
}
