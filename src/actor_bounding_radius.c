/* actor_bounding_radius 0x18ccb8: the actor's bounding radius (+0x130) is half the length of its box size (+0x140..), the root taken on VU0 (verified). */
#include "actor.h"

void actor_bounding_radius(Actor *actor)
{
    actor->bounding_radius =
        vu0_sqrt(actor->box_size_x * actor->box_size_x + actor->height * actor->height +
                 actor->box_size_z * actor->box_size_z) * 0.5f;
}
