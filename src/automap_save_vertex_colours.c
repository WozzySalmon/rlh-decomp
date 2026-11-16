/* automap_save_vertex_colours 0x165cd8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * For every floor, keeps a copy of the geometry's vertex colours (RGBA, 4 bytes per vertex) in a newly allocated
 * buffer (the floor's saved_colours slot, +0x1c4), if the geometry has colours. The floor count sits right
 * after the 11 floors (0x2e1848). */
#include "automap.h"
#include "save.h"

void automap_save_vertex_colours(void)
{
    int i;

    for (i = 0; i < automap_floor_table.floor_count; i++) {
        AutomapFloor *floor = &automap_floor_table.floors[i];
        void *copy = mem_alloc_tracked(floor->vertex_count * 4);

        *(void **)floor->saved_colours = copy;
        if (floor->geometry->colours)
            memcpy(copy, floor->geometry->colours, floor->vertex_count * 4);
    }
}
