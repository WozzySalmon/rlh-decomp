/* collision_gather_wall_segments 0x1a3d28: copies into `walls` each per-frame wall segment that this actor's kind collides with (kind 6 skips mask 0x40000000, kind 5 0x20000000, kind 7 0x10000000 unless it is type 0x1c with model 0x5c while game_state is 0x41, kind 0x13 the sign bit), whose height band overlaps y .. y + step and whose segment touches the circle of radius `reach` round `at` (verified). */
#include "collision.h"
#include "screen.h"

void collision_gather_wall_segments(Actor *actor, RwV3d *at, WallList *walls, float step, float reach)
{
    XzPoint centre, a, b;
    float y = at->y, top = y + step;
    int i, skip;
    unsigned int mask;

    centre.x = at->x;
    centre.z = at->z;
    for (i = 0; i < frame_walls.count; i++) {
        mask = frame_walls.kind[i];
        skip = 0;
        switch (actor->kind) {
        case 6:
            skip = (mask & 0x40000000) != 0;
            break;
        case 5:
            skip = (mask & 0x20000000) != 0;
            break;
        case 7:
            if (mask & 0x10000000)
                skip = !(actor->type == 0x1c && actor->model == 0x5c && game_state == 0x41);
            break;
        case 0x13:
            skip = (int)mask < 0;
            break;
        }
        if (skip)
            continue;
        if (top < frame_walls.low[i])
            continue;
        if (frame_walls.high[i] < y)
            continue;
        a = frame_walls.a[i];
        b = frame_walls.b[i];
        if (collision_segment_in_circle(&a, &b, &centre, reach) == 1)
            wall_list_add(walls, &a, &b);
    }
}
