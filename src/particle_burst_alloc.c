/* particle_burst_alloc 0x1bcb98: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since writing
 * the particles, cell_count and cursor stores in that order puts the cell_count store in the count branch's delay slot).
 * bitmap_slots[1] is the texture the original reads at 0x3c1060+4, the slot loop is a while (a do/while is phony
 * to loop.c and loses the two daddu t0,t1,zero boundary copies), burst->particles and the clear loop share one
 * pointer, the two arg stores share one address, the scaling statements come before the stamp and the accel after
 * it, and the loop test and the raster store use index*size + base (the addu's operand order).
 * Writing the particles, cell_count and cursor stores in that order puts the cell_count store in the count branch's
 * delay slot without a memory fence.
 * Takes a burst slot (a free one, else the oldest whose cell_count is 0) and a run of count
 * particles from the ring, and sets the burst up; returns the slot. */
#include "burst.h"
#include "fx.h"
#include "screen.h"
#include "bitmap.h"

OWN(0x4104f4, int particle_system_ready);
OWN(0x4104f8, int burst_ring_next);

int particle_burst_alloc(int count, RwV3d *position, float size_rate, Vec4f *rates, float life, float arg_b, float arg_c, float arg_e)
{
    int start;
    int slot;
    int best;
    unsigned int oldest;
    ParticleBurst *burst;
    Vec4f scaled;
    RwV3d accel;
    int i;
    BurstParticle *particle;

    if (particle_system_ready == 0)
        particle_burst_reset();
    start = burst_ring_next;
    start = (start + count > 1024) ? 0 : start;
    burst_ring_next = start + count;
    if (!(burst_ring_next < 1024))
        burst_ring_next = 0;

    slot = 0;
    best = 0;
    oldest = 0xffffffff;
    /* the index*size + base sum (the original's operand order) gives the loop test's addu and its register */
    while (slot < 256 && ((ParticleBurst *)(slot * (int)sizeof(ParticleBurst) + (int)particle_bursts))->stamp != 0) {
        ParticleBurst *pb = &particle_bursts[slot];
        unsigned int stamp = pb->stamp;
        if (stamp < oldest && !pb->cell_count) {
            oldest = stamp;
            best = slot;
        }
        slot++;
    }
    if (slot == 256)
        slot = best;

    burst = &particle_bursts[slot];
    scaled.v[0] = rates->v[0] * 0.033333335f;
    scaled.v[1] = rates->v[1] * 0.033333335f;
    scaled.v[2] = rates->v[2] * 0.033333335f;
    scaled.v[3] = rates->v[3] * 0.033333335f;
    burst->stamp = update_counter;
    accel.x = position->x * 0.0011111113f;
    accel.y = position->y * 0.0011111113f;
    accel.z = position->z * 0.0011111113f;
    burst->accel.x = accel.x;
    burst->accel.y = accel.y;
    burst->accel.z = accel.z;
    burst->count = count;
    {
        Vec4f *dst = &particle_bursts[slot].colour_step;
        *dst = scaled;
    }
    burst->drag = arg_e;
    burst->size_rate = size_rate * 0.033333335f;
    burst->life = (short)(int)(life * 30.0f + 0.5f);
    particle = &burst_particles[start];
    burst->particles = particle;
    burst->cell_count = 0;
    burst->cursor = 0;
    if (count > 0) {
        short *life = &particle->life;
        i = count;
        do {
            *life = 0;
            i--;
            life += 32;
        } while (i != 0);
    }
    if (bitmap_slots[1] != 0)
        /* bitmap_slots[1] is the particle texture (include/fx.h's particle_texture at 0x3c1064) */
        ((ParticleBurst *)(slot * (int)sizeof(ParticleBurst) + (int)particle_bursts))->raster = *(void **)bitmap_slots[1];
    {
        ParticleBurst *end = &particle_bursts[slot];
        end->tex_u = arg_b;
        end->tex_v = arg_c;
    }
    return slot;
}
