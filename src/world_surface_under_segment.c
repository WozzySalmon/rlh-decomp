/* world_surface_under_segment 0x1b7180: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * vectors are copied field by field (not as a block), surface is the unsigned version of -1 assigned after
 * hit.hit, and the base-world result is tested as found && hit.sector so both failures share the one return).
 * The surface id under a segment: the
 * first loaded section (0..29) it hits, else the base world; the id is the
 * hit sector's table entry plus the sector's base. -1 when nothing is hit. */
#include "sound.h"
#include "collision.h"

int world_surface_under_segment(RwV3d *from, RwV3d *to)
{
    WorldSegmentHit hit;
    RwV3d a, b;
    unsigned int i = 0;
    int found = 0;
    unsigned int surface;

    hit.hit = 0;
    surface = -1;
    do {
        void *world = world_sections[i].world;
        if (world) {
            a.x = from->x;
            a.y = from->y;
            a.z = from->z;
            b.x = to->x;
            b.y = to->y;
            b.z = to->z;
            found = world_segment_hit_test(world, &a, &b, &hit);
        }
        if (!found)
            i++;
    } while (!found && i < WORLD_SECTIONS);
    if (!found) {
        a.x = from->x;
        a.y = from->y;
        a.z = from->z;
        b.x = to->x;
        b.y = to->y;
        b.z = to->z;
        found = world_segment_hit_test(world_sections[WORLD_BASE].world, &a, &b, &hit);
    }
    if (found && hit.sector)
        surface = hit.sector->surfaces[hit.triangle_index][0] + hit.sector->surface_base;
    return surface;
}
