/* wave_add_near_alt 0x186918: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Takes a shockwave ring from the free list (nothing if none), copies the 128-byte template record wave_template_near_alt over it, copies the caller's matrix into it at +0x30, zeroes progress and prev, and pushes it on the front of the active list (verified words). */
#include "bolt.h"

void wave_add_near_alt(RwMatrix *m)
{
    WaveRecord *ring = (WaveRecord *)wave_system.free;

    if (ring == 0)
        return;
    wave_system.free = ring->next;
    *ring = wave_template_near_alt;
    ring->matrix = *m;
    ring->prev = 0;
    ring->progress = 0;
    ring->next = wave_system.active;
    if (wave_system.active != 0)
        wave_system.active->prev = (WaveRing *)ring;
    wave_system.active = (WaveRing *)ring;
}
