/* fx_emitters_update 0x1bd6a0: byte for byte the original's (match_check.py: MATCH, 2026-11-19).
 * Each update, for every active burst emitter: spawn per_update jittered particles while ticks_left > 0, then age
 * and move its particles (colour steps clamped to 0..255, alpha below 0 kills the particle, velocity with drag,
 * spin wrapped to +-2048); an emitter with no live particle is disabled (verified from the words).
 *
 * The shape the match needed (each verified by match_check): every burst field read as (&particle_bursts[i])->field
 * (the original multiplies i by 160 again in each block and adds the field offset last); the spawn velocity
 * copied through a pointer to it; the four colour channels written out one by one; p stepped at the top of the
 * particle loop when n > 0 (the original's movz); drag read once before that loop; the velocity updated through a
 * pointer to it (the original keeps those loads and stores in order). */
#include "fx.h"
#include "burst.h"
#include "rand.h"

/* The burst being updated, as the original addresses it. */
#define BURST (&particle_bursts[i])

void fx_emitters_update(void)
{
    int i;

    for (i = 0; i < 256; i++) {
        BurstParticle *p;
        int alive, n;
        float drag;

        if (BURST->ticks_left > 0) {
            int s;

            for (s = 0; s < BURST->per_update; s++) {
                float spread = BURST->spread / 180.0f;
                RwV3d v;

                {
                    RwV3d *sv = &BURST->spawn_velocity;

                    v.x = sv->x;
                    v.y = sv->y;
                    v.z = sv->z;
                }
                v.x *= rand_float_range(-spread, spread) + 1.0f;
                v.y *= rand_float_range(-spread, spread) + 1.0f;
                v.z *= rand_float_range(-spread, spread) + 1.0f;
                particle_burst_add(i, &BURST->spawn_position, &v, BURST->spawn_f12,
                                   (Vec4f *)BURST->spawn_colour, 0.0f, 0.0f, 0.0f, 0.0f, 0);
            }
            BURST->ticks_left--;
        }
        if (BURST->stamp == 0)
            continue;
        n = 0;
        alive = 0;
        p = BURST->particles;
        drag = BURST->drag;
        for (; n < BURST->count; n++) {
            float keep;
            short spin;

            if (n > 0)
                p++;
            if (--p->life < 0)
                continue;
            p->current_size += p->size;
            if (p->current_size < 0.0f) {
                p->life = -1;
                continue;
            }
            p->colour.v[0] += BURST->colour_step.v[0];
            if (p->colour.v[0] < 0.0f)
                p->colour.v[0] = 0.0f;
            else if (255.0f < p->colour.v[0])
                p->colour.v[0] = 255.0f;
            p->colour.v[1] += BURST->colour_step.v[1];
            if (p->colour.v[1] < 0.0f)
                p->colour.v[1] = 0.0f;
            else if (255.0f < p->colour.v[1])
                p->colour.v[1] = 255.0f;
            p->colour.v[2] += BURST->colour_step.v[2];
            if (p->colour.v[2] < 0.0f)
                p->colour.v[2] = 0.0f;
            else if (255.0f < p->colour.v[2])
                p->colour.v[2] = 255.0f;
            p->colour.v[3] += BURST->colour_step.v[3];
            if (p->colour.v[3] < 0.0f) {
                p->life = -1;
                continue;
            } else if (255.0f < p->colour.v[3])
                p->colour.v[3] = 255.0f;
            keep = 1.0f - drag;
            {
                RwV3d *vel = &p->velocity;

                vel->x += BURST->accel.x;
                p->spin_a += p->spin_b;
                spin = p->spin_a;
                vel->y += BURST->accel.y;
                vel->z += BURST->accel.z;
                vel->x *= keep;
                vel->y *= keep;
                vel->z *= keep;
                p->position.x += vel->x;
                p->position.y += vel->y;
                p->position.z += vel->z;
            }
            if (spin < 0)
                p->spin_a += 2048;
            else if (spin > 2048)
                p->spin_a -= 2048;
            alive++;
        }
        if (alive == 0)
            fx_emitter_disable(i);
    }
}
