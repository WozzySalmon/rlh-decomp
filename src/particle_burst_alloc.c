/* particle_burst_alloc 0x1bcb98: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 186 words, original
 * 186; the locked store (+44) is scheduled after the loop's count test where the original has it before;
 * 2026-11-20: was a forced match, its empty asm dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: bitmap_slots[1] is
 * the texture the original reads at 0x3c1060+4, the slot loop is a while (a do/while is phony to loop.c and loses
 * the two daddu t0,t1,zero boundary copies), burst->particles and the clear loop share one pointer, the two arg
 * stores share one address, the scaling statements come before the stamp and the accel after it, the loop test and
 * the raster store use index*size + base (the addu's operand order), and a memory fence holds burst->locked after
 * the particles store.
 * Takes a burst slot (a free one, else the oldest not locked) and a run of count
 * particles from the ring, and sets the burst up; returns the slot. */
#include "burst.h"
#include "fx.h"
#include "screen.h"
#include "bitmap.h"

OWN(0x4104f4, int particle_system_ready);
OWN(0x4104f8, int burst_ring_next);

int particle_burst_alloc(int count, RwV3d *position, Vec4f *rates, float size_rate, float life, float arg_b, float arg_c, float arg_e)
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
        if (stamp < oldest && !pb->locked) {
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
    burst->cursor = 0;
    particle = &burst_particles[start];
    burst->particles = particle;
    burst->locked = 0;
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
        end->arg_b = arg_b;
        end->arg_c = arg_c;
    }
    return slot;
}
