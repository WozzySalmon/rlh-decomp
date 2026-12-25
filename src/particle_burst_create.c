/* particle_burst_create 0x1bced0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, burst_ring_next
 * and burst_alt_next declared OWN (the original reaches them gp-relative, so they are this file's own), and the
 * two flag-byte stores written cell_count then atlas_first_cell to come out in the original's order).
 * Allocates a burst of `count` particles
 * (particle_burst_alloc with the two floats and no extra arguments), puts
 * its particles in the second 128-entry ring instead of the main one
 * (giving the main ring back what alloc took), binds the texture and sets
 * the burst's two flag bytes. Returns the slot, negative if none. */
#include "explosion.h"
#include "burst.h"
#include "bitmap.h"

OWN(0x4104f8, int burst_ring_next);   /* this file's own: the original reaches it gp-relative */
OWN(0x410500, int burst_alt_next);    /* this file's own: the original reaches it gp-relative */

int particle_burst_create(int count, RwV3d *position, void *colour, int texture, int byte_a, int byte_b, float f12, float f13)
{
    int saved_next = burst_ring_next;
    int slot = particle_burst_alloc(count, position, f12, colour, f13, 0.0f, 0.0f, 0.0f);
    int next, start;
    ParticleBurst *burst;
    void **entry;

    if (slot >= 0) {
        burst_ring_next = saved_next;
        next = burst_alt_next;
        start = 0;
        if (!(128 < next + count))
            start = next;
        burst_alt_next = next + count;
        if (next + count >= 128)
            burst_alt_next = 0;
        burst = &particle_bursts[slot];
        entry = (void **)bitmap_slots[texture];
        burst->particles = &burst_alt_particles[start];
        if (entry)
            burst->raster = *entry;
        burst->cell_count = byte_b;
        burst->atlas_first_cell = byte_a;
    }
    return slot;
}
