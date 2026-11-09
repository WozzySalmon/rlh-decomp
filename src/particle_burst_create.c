/* particle_burst_create 0x1bced0: allocates a burst of `count` particles
 * (particle_burst_alloc with the two floats and no extra arguments), puts
 * its particles in the second 128-entry ring instead of the main one
 * (giving the main ring back what alloc took), binds the texture and sets
 * the burst's two flag bytes. Returns the slot, negative if none. */
#include "explosion.h"
#include "burst.h"
#include "bitmap.h"

int particle_burst_create(int count, RwV3d *position, void *colour, int texture, int byte_a, int byte_b, float f12, float f13)
{
    int saved_next = burst_ring_next;
    int slot = particle_burst_alloc(count, position, colour, f12, f13, 0.0f, 0.0f, 0.0f);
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
        burst->unknown_94 = byte_a;
        burst->locked = byte_b;
    }
    return slot;
}
