/* fx_emitters_update 0x1bd6a0: each update, for every active burst emitter:
 * spawn per_update jittered particles while ticks_left > 0, then age and
 * move its particles (colour steps clamped to 0..255, velocity with drag,
 * spin wrapped to +-2048); an emitter with no live particle is disabled. */
#include "fx.h"
#include "burst.h"
#include "rand.h"

void fx_emitters_update(void)
{
    int i;

    for (i = 0; i < 256; i++) {
        ParticleBurst *e = &particle_bursts[i];
        BurstParticle *p;
        int alive, n;

        if (e->ticks_left > 0) {
            if (e->per_update > 0) {
                int s = 0;
                do {
                    float spread = e->spread / 180.0f;
                    float v[3];
                    v[0] = e->spawn_velocity.x;
                    v[1] = e->spawn_velocity.y;
                    v[2] = e->spawn_velocity.z;
                    v[0] *= rand_float_range(-spread, spread) + 1.0f;
                    v[1] *= rand_float_range(-spread, spread) + 1.0f;
                    v[2] *= rand_float_range(-spread, spread) + 1.0f;
                    particle_burst_add(i, &e->spawn_position, (RwV3d *)v, e->spawn_f12, (Vec4f *)e->spawn_colour, 0.0f, 0.0f, 0.0f, 0.0f, 0);
                    s++;
                } while (s < e->per_update);
            }
            e->ticks_left--;
        }
        if (e->stamp == 0)
            continue;
        alive = 0;
        p = (BurstParticle *)e->particles;
        for (n = 0; n < e->count; n++, p++) {
            short life = (short)((unsigned short)p->life - 1);
            float *col = (float *)&p->vec4;
            float keep;
            int k, spin;

            p->life = life;
            if (life < 0)
                continue;
            p->current_size = p->current_size + p->size;
            if (p->current_size < 0.0f) {
                p->life = -1;
                continue;
            }
            for (k = 0; k < 4; k++) {
                float c = col[k] + e->colour_step.v[k];
                if (c < 0.0f) {
                    if (k == 3) {
                        col[k] = c;
                        p->life = -1;
                        goto next;
                    }
                    col[k] = 0.0f;
                } else if (255.0f < c) {
                    col[k] = 255.0f;
                } else {
                    col[k] = c;
                }
            }
            keep = 1.0f - e->drag;
            p->velocity.x += e->accel.x;
            spin = (unsigned short)p->spin_a + (unsigned short)p->spin_b;
            p->spin_a = spin;
            p->velocity.y += e->accel.y;
            p->velocity.z += e->accel.z;
            p->velocity.x *= keep;
            p->velocity.y *= keep;
            p->velocity.z *= keep;
            p->position.x += p->velocity.x;
            p->position.y += p->velocity.y;
            p->position.z += p->velocity.z;
            if ((short)spin < 0)
                p->spin_a = spin + 2048;
            else if ((short)spin >= 2049)
                p->spin_a = spin - 2048;
            alive++;
        next:;
        }
        if (alive == 0)
            fx_emitter_disable(i);
    }
}
