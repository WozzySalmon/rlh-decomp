/* explosion_smoke_puffs 0x1d5d50: byte for byte the original's (match_check.py: MATCH, 2026-11-12,
 * particle_burst_add's parameters in the original's order: the size float 4th, keep_size last (batch r103)).
 * Adds four smoke puffs to a new particle
 * burst, each at the explosion's point (its attached actor's position when
 * it has one) offset by three bell-shaped random amounts times `size`;
 * every puff has `size` and the colour at explosion_smoke_colour, no
 * velocity. `lead` goes to particle_burst_create as its last float
 * (verified from the disassembly; the burst's other arguments are
 * constants: 4, 51, 0, 16, 0.1). */
#include "explosion.h"
#include "burst.h"
#include "rand.h"
#include "system.h"

void explosion_smoke_puffs(Actor *actor, float size, float lead)
{
    RwV3d velocity;
    Vec4f none, smoke;
    int burst, i;

    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    memset(&none, 0, 16);
    smoke = explosion_smoke_colour;
    burst = particle_burst_create(4, &velocity, &none, 51, 0, 16, 0.1f, lead);
    for (i = 0; i < 4; i++) {
        RwV3d offset, pos, *at;
        float dx, dy, dz;

        dx = rand_bell() * size;
        dy = rand_bell() * size;
        dz = rand_bell() * size;
        offset.x = dx;
        offset.y = dy;
        offset.z = dz;
        at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        {
            float px = at->x + offset.x;
            float py = at->y + offset.y;
            float pz = at->z + offset.z;

            pos.x = px;
            pos.y = py;
            pos.z = pz;
        }
        particle_burst_add(burst, &pos, &velocity, size, &smoke, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    }
}
