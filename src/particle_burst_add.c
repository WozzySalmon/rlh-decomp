/* particle_burst_add 0x1bd210: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the scaled
 * velocity goes through a stack RwV3d copied field by field through the field's own base, the size arms each store
 * and merge, and the burst is reached by the array expression in the size arm and the tail).
 * Fills the burst's next particle (position, velocity per second / 30, a colour, life, spin, size) and advances the
 * burst's cursor round its run. */
#include "burst.h"
#include "system.h"
#include "creature.h"
#include "screen.h"
#include "rand.h"

void particle_burst_add(unsigned int index, RwV3d *position, RwV3d *velocity, float f12, Vec4f *vec4, float size_rate, float life_spread, float f15, float f16, int keep_size)
{
    ParticleBurst *burst;
    BurstParticle *particle;
    RwV3d vel;
    int cursor;

    if (index > 256)
        return;
    burst = &particle_bursts[index];
    cursor = burst->cursor;
    particle = burst->particles + cursor;
    particle->position.x = position->x;
    particle->position.y = position->y;
    particle->position.z = position->z;
    /* the scaled velocity goes through a stack copy: the original stores all
     * three to the frame and copies the fields back out (verified: its words) */
    vel.x = velocity->x * 0.033333335f;
    vel.y = velocity->y * 0.033333335f;
    vel.z = velocity->z * 0.033333335f;
    {
        /* through the velocity field's own base: the original stores x off the
         * particle and y, z off that base (verified: its words) */
        RwV3d *pv = &particle->velocity;
        pv->x = vel.x;
        pv->y = vel.y;
        pv->z = vel.z;
    }
    particle->current_size = f12;
    particle->colour = *vec4;
    if (life_spread > 1e-6) {
        particle->life = (int)(rand_bell() * life_spread * (float)burst->life + (float)burst->life + 0.5f);
    } else if (life_spread < -1e-6) {
        particle->life = (int)(__builtin_fabsf(life_spread) * 30.0f);
    } else {
        particle->life = burst->life;
    }
    particle->life_start = particle->life;
    particle->spin_a = (int)(f15 / 360.0f * 2048.0f);
    particle->spin_b = (int)(f16 / 360.0f * 2048.0f * 0.033333335f);
    if (keep_size == 0) {
        if (__builtin_fabsf(size_rate) > 1e-6)
            particle->size = size_rate * 0.033333335f;
        else
            particle->size = (particle_bursts + index)->size_step;   /* the array again, not the burst local: the original recomputes 160 * index here (verified) */
    } else {
        particle->size = (particle->size - 1.0f) * particle->current_size / (float)(short)particle->life_start;
    }
    {
        /* the tail too: the original recomputes the burst's address from index
         * (verified: its mult and addiu s4+12160 appear again here) */
        ParticleBurst *b = &particle_bursts[index];
        b->stamp = update_counter;
        b->cursor = cursor < b->count - 1 ? cursor + 1 : 0;
    }
}
