/* particle_burst_set 0x1bcfb8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the scaled
 * velocity is stored through chained assignments into a second, unused vector, and the particle loop works from a
 * pointer to each particle's velocity).
 * Updates a live burst: position, the four rates, and for each of its particles the size, velocity (per second /
 * 30) and life (seconds x 30); a null argument leaves that part alone. */
#include "burst.h"

void particle_burst_set(unsigned int index, RwV3d *position, float *size, Vec4f *rates, RwV3d *velocity, float *life)
{
    ParticleBurst *burst;
    RwV3d step;
    /* The original scales the velocity into a second local too and never
     * reads it back (verified: three stores at sp+16, no load). Kept so the
     * frame and the register assignment stay the original's. */
    RwV3d scaled;
    int n;
    BurstParticle *particle;
    RwV3d *vel;

    if (index > 256)
        return;
    burst = &particle_bursts[index];
    if (burst->stamp == 0)
        return;
    if (velocity) {
        step.x = scaled.x = velocity->x * 0.033333335f;
        step.y = scaled.y = velocity->y * 0.033333335f;
        step.z = scaled.z = velocity->z * 0.033333335f;
    }
    if (position) {
        burst->accel.x = position->x;
        burst->accel.y = position->y;
        burst->accel.z = position->z;
    }
    if (rates) {
        burst->colour_step.v[0] = rates->v[0] * 0.033333335f;
        burst->colour_step.v[1] = rates->v[1] * 0.033333335f;
        burst->colour_step.v[2] = rates->v[2] * 0.033333335f;
        burst->colour_step.v[3] = rates->v[3] * 0.033333335f;
    }
    n = burst->count;
    if (n > 0) {
        particle = burst->particles;
        do {
            if (size)
                particle->size = *size;
            if (velocity) {
                /* the original walks the loop at each particle's velocity:
                 * size is at +36 off this pointer, not at +52 off the record
                 * (verified: the words). */
                vel = &particle->velocity;
                vel->x = step.x;
                vel->y = step.y;
                vel->z = step.z;
            }
            if (life)
                particle->life = (int)(*life * 30.0f);
            n--;
            particle++;
        } while (n != 0);
    }
}
