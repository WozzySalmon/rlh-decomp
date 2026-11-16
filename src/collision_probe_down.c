/* collision_probe_down 0x1a3928: byte for byte the original's (match_check.py: MATCH, 2026-11-12, each copy of
 * *from goes through a stack temporary).
 * Casts a line straight down `distance` from *from through the collision hull; on a hit writes the height of the
 * hit to *out and returns 1 (verified). */
#include "collision.h"

int collision_probe_down(RwV3d *from, float *out, float distance)
{
    LineIntersection line;
    RwV3d tmp;
    float best;
    void *found;

    line.type = 1;
    /* The original copies *from through a stack temporary, once for each end of
     * the line (verified: ldl/ldr to the temporary, then sdl/sdr to the line,
     * twice), so each copy is written out here. */
    tmp = *from;
    line.start = tmp;
    tmp = *from;
    line.end = tmp;
    best = 2.0f;
    line.end.y = line.end.y - distance;
    found = rw_world_line_intersect(collision_world, &line, collision_min_hit_cb, &best);
    if (found && best <= 1.0f) {
        *out = from->y - distance * best;
        return 1;
    }
    return 0;
}
