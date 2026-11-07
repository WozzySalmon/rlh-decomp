/* world_surface_under_segment 0x1b7180: the surface id under a segment: the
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
    int surface = -1;

    hit.hit = 0;
    do {
        void *world = world_sections[i].world;
        if (world) {
            a = *from;
            b = *to;
            found = world_segment_hit_test(world, &a, &b, &hit);
        }
        if (!found)
            i++;
    } while (!found && i < WORLD_SECTIONS);
    if (!found) {
        a = *from;
        b = *to;
        if (!world_segment_hit_test(world_sections[WORLD_BASE].world, &a, &b, &hit))
            return -1;
    }
    if (hit.sector)
        surface = hit.sector->surfaces[hit.triangle_index][0] + hit.sector->surface_base;
    return surface;
}
