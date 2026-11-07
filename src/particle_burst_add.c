/* particle_burst_add 0x1bd210: fills the burst's next particle (position, velocity per second / 30, a vec4, life, spin, size) and advances the burst's cursor round its run. */
#include "burst.h"
#include "system.h"
#include "creature.h"
#include "screen.h"
#include "rand.h"

void particle_burst_add(unsigned int index, RwV3d *position, RwV3d *velocity, Vec4f *vec4, int keep_size, float f12, float size_rate, float life_spread, float f15, float f16)
{
    ParticleBurst *burst;
    BurstParticle *particle;
    int cursor;
    float size;

    if (index > 256)
        return;
    burst = &particle_bursts[index];
    cursor = burst->cursor;
    particle = burst->particles + cursor;
    particle->position.x = position->x;
    particle->position.y = position->y;
    particle->position.z = position->z;
    particle->velocity.x = velocity->x * 0.033333335f;
    particle->velocity.y = velocity->y * 0.033333335f;
    particle->velocity.z = velocity->z * 0.033333335f;
    particle->unknown_30 = f12;
    particle->vec4 = *vec4;
    if (life_spread > 1e-6) {
        particle->life = (int)(rand_bell() * life_spread * (float)burst->life + (float)burst->life + 0.5f);
    } else if (life_spread >= -1e-6) {
        particle->life = burst->life;
    } else {
        particle->life = (int)(__builtin_fabsf(life_spread) * 30.0f);
    }
    particle->life_start = particle->life;
    particle->spin_a = (int)(f15 / 360.0f * 2048.0f);
    particle->spin_b = (int)(f16 / 360.0f * 2048.0f * 0.033333335f);
    if (keep_size == 0) {
        if (__builtin_fabsf(size_rate) > 1e-6)
            size = size_rate * 0.033333335f;
        else
            size = burst->unknown_78;
    } else {
        size = (particle->size - 1.0f) * particle->unknown_30 / (float)(short)particle->life_start;
    }
    particle->size = size;
    burst->stamp = update_counter;
    burst->cursor = cursor < burst->count - 1 ? cursor + 1 : 0;
}
