/* particle_burst_alloc 0x1bcb98: takes a burst slot (a free one, else the oldest not locked) and a run of count particles from the ring, and sets the burst up; returns the slot. */
#include "burst.h"
#include "fx.h"
#include "screen.h"

int particle_burst_alloc(int count, RwV3d *position, Vec4f *rates, float size_rate, float life, float arg_b, float arg_c, float arg_e)
{
    int start;
    int slot = 0;
    int best = 0;
    unsigned int oldest = 0xffffffff;
    ParticleBurst *burst;
    Vec4f scaled;
    int i;
    BurstParticle *particle;

    if (particle_system_ready == 0)
        particle_burst_reset();
    start = burst_ring_next;
    if (start + count > 1024)
        start = 0;
    burst_ring_next = start + count;
    if (!(burst_ring_next < 1024))
        burst_ring_next = 0;

    if (particle_bursts[0].stamp != 0) {
        do {
            unsigned int stamp = particle_bursts[slot].stamp;
            if (stamp < oldest && !particle_bursts[slot].locked) {
                oldest = stamp;
                best = slot;
            }
            slot++;
        } while (slot < 256 && particle_bursts[slot].stamp != 0);
    }
    if (slot == 256)
        slot = best;

    burst = &particle_bursts[slot];
    scaled.v[0] = rates->v[0] * 0.033333335f;
    scaled.v[1] = rates->v[1] * 0.033333335f;
    scaled.v[2] = rates->v[2] * 0.033333335f;
    scaled.v[3] = rates->v[3] * 0.033333335f;
    burst->stamp = update_counter;
    burst->position.x = position->x * 0.0011111113f;
    burst->position.y = position->y * 0.0011111113f;
    burst->position.z = position->z * 0.0011111113f;
    burst->count = count;
    burst->rates = scaled;
    burst->arg_e = arg_e;
    burst->size_rate = size_rate * 0.033333335f;
    burst->life = (short)(int)(life * 30.0f + 0.5f);
    burst->cursor = 0;
    burst->particles = &burst_particles[start];
    burst->locked = 0;
    if (count > 0) {
        particle = &burst_particles[start];
        for (i = count; i != 0; i--) {
            particle->life = 0;
            particle++;
        }
    }
    if (particle_texture != 0)
        burst->raster = *particle_texture;
    burst->arg_c = arg_c;
    burst->arg_b = arg_b;
    return slot;
}
