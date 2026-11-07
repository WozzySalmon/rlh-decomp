/* explosion_smoke_puffs 0x1d5d50: adds four smoke puffs to a new particle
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
    burst = particle_burst_create(4, &velocity, &none, 51, 0, 16, 0.1f, lead);
    smoke = explosion_smoke_colour;
    for (i = 0; i < 4; i++) {
        RwV3d offset, pos, *at;

        offset.x = rand_bell() * size;
        offset.y = rand_bell() * size;
        offset.z = rand_bell() * size;
        at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        pos.x = at->x + offset.x;
        pos.y = at->y + offset.y;
        pos.z = at->z + offset.z;
        particle_burst_add(burst, &pos, &velocity, &smoke, 0, size, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}
