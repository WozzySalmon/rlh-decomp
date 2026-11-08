/* automap_save_vertex_colours 0x165cd8: matching trial (MATCH, 2026-11-08). For every floor, keeps a copy of the geometry's vertex colours (RGBA, 4 bytes per vertex) in a newly allocated buffer (the floor's +0x1c4 slot), if the geometry has colours. The floor count sits right after the 11 floors (0x2e1848). */
#include "automap.h"
#include "save.h"
typedef struct AutomapFloorTable {
    AutomapFloor floors[11];
    char unknown_1474[20];
    int floor_count;
} AutomapFloorTable;
extern AutomapFloorTable automap_floor_table AT(0x2e03c0);

void automap_save_vertex_colours(void)
{
    int i;

    for (i = 0; i < automap_floor_table.floor_count; i++) {
        AutomapFloor *floor = &automap_floor_table.floors[i];
        void *copy = mem_alloc_tracked(floor->vertex_count * 4);

        *(void **)floor->unknown_1c4 = copy;
        if (floor->geometry->colours)
            memcpy(copy, floor->geometry->colours, floor->vertex_count * 4);
    }
}
