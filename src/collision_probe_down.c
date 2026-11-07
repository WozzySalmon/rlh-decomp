/* collision_probe_down 0x1a3928: casts a line straight down `distance` from *from through the collision hull; on a hit writes the height of the hit to *out and returns 1 (verified). */
#include "collision.h"

int collision_probe_down(RwV3d *from, float *out, float distance)
{
    LineIntersection line;
    float best;
    void *found;

    line.type = 1;
    line.start = *from;
    line.end = *from;
    best = 2.0f;
    line.end.y = line.end.y - distance;
    found = rw_world_line_intersect(collision_world, &line, collision_min_hit_cb, &best);
    if (found && best <= 1.0f) {
        *out = from->y - distance * best;
        return 1;
    }
    return 0;
}
