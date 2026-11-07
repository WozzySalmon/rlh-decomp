/* body_ground_probe 0x1a6a58: puts the body on the ground a cast 3 down finds (from 1 above its position less its offset); skipped, and the flag at +0x150 cleared, when that flag was set (verified). */
#include "collision.h"

void body_ground_probe(Body *b)
{
    RwV3d from;
    float ground[4];

    if (b->ground_snapped) {
        b->ground_snapped = 0;
        return;
    }
    from.y = b->pos.y - b->from_actor.y;
    from.z = b->pos.z - b->from_actor.z;
    from.x = b->pos.x - b->from_actor.x;
    from.y = from.y + 1.0f;
    if (collision_probe_down(&from, ground, 3.0f) == 1)
        b->pos.y = ground[0] + b->from_actor.y;
}
