/* particle_burst_set 0x1bcfb8: updates a live burst: position, the four rates, and for each of its particles the size, velocity (per second / 30) and life (seconds x 30); a null argument leaves that part alone. */
#include "burst.h"

void particle_burst_set(unsigned int index, RwV3d *position, float *size, Vec4f *rates, RwV3d *velocity, float *life)
{
    ParticleBurst *burst;
    RwV3d step;
    int n;
    BurstParticle *particle;

    if (index > 256)
        return;
    burst = &particle_bursts[index];
    if (burst->stamp == 0)
        return;
    if (velocity) {
        step.x = velocity->x * 0.033333335f;
        step.y = velocity->y * 0.033333335f;
        step.z = velocity->z * 0.033333335f;
    }
    if (position) {
        burst->position.x = position->x;
        burst->position.y = position->y;
        burst->position.z = position->z;
    }
    if (rates) {
        burst->rates.v[0] = rates->v[0] * 0.033333335f;
        burst->rates.v[1] = rates->v[1] * 0.033333335f;
        burst->rates.v[2] = rates->v[2] * 0.033333335f;
        burst->rates.v[3] = rates->v[3] * 0.033333335f;
    }
    n = burst->count;
    if (n > 0) {
        particle = burst->particles;
        do {
            if (size)
                particle->size = *size;
            if (velocity) {
                particle->velocity.x = step.x;
                particle->velocity.y = step.y;
                particle->velocity.z = step.z;
            }
            if (life)
                particle->life = (int)(*life * 30.0f);
            n--;
            particle++;
        } while (n != 0);
    }
}
