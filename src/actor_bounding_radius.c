/* actor_bounding_radius 0x18ccb8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the three
 * size fields are read through one pointer to box_size_x (the original's addiu v0,a0,320)).
 * The actor's bounding radius (+0x130) is half the length of its box size (+0x140..), the root taken on VU0
 * (verified). */
#include "actor.h"

void actor_bounding_radius(Actor *actor)
{
    float *size = &actor->box_size_x;

    actor->bounding_radius = vu0_sqrt(size[0] * size[0] + size[1] * size[1] + size[2] * size[2]) * 0.5f;
}
