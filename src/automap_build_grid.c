/* automap_build_grid 0x165d68: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 223 words, original 223; only one basic block's instruction order differs (the bounds stores, the two cell-size divisions and count = 0), every instruction and register is the original's).
 * For each loaded floor with geometry: finds the bounds of its vertices (x and y), sets the grid's origin and cell
 * size (a tenth of the floor's width and height plus 0.5), and builds the 10 x 10 grid of triangles: for each
 * cell, in the floor's cell_triangles list (allocated for 4 entries per triangle, shrunk at the end), the indices
 * of the triangles that overlap the cell (automap_tri_box), each cell recording its first and end index. A floor
 * without geometry only warns (verified: disassembly; the port's note). */
#include "automap.h"
#include "system.h"

void automap_build_grid(void)
{
    int n;

    for (n = 0; n < automap_floor_table.floor_count; n++) {
        AutomapFloor *floor = &automap_floor_table.floors[n];
        AutomapGeometry *geometry = floor->geometry;
        RwV3d *vertices;
        float min_x, max_x, min_y, max_y;
        unsigned int tri_count;
        AutomapTriangle *triangles;
        unsigned short count;
        int v;
        int row;
        int col;

        if (geometry == 0) {
            debug_printf("Warning: no automap data for map %d\n", n);
            continue;
        }
        vertices = floor->vertices;
        min_x = max_x = vertices[0].x;
        min_y = max_y = vertices[0].y;
        {
            /* nudge: the original keeps the count in a1 and compares it signed; the field read alone
             * gives a2, a nudge for nothing else in the function gives it. */
            register int vlimit asm("$5");

            vlimit = floor->vertex_count;
            for (v = 0; v < vlimit; v++) {
                if (vertices[v].x < min_x)
                    min_x = vertices[v].x;
                if (max_x < vertices[v].x)
                    max_x = vertices[v].x;
                if (vertices[v].y < min_y)
                    min_y = vertices[v].y;
                if (max_y < vertices[v].y)
                    max_y = vertices[v].y;
            }
        }
        /* nudge: loop.c hoists both plain reads into the vertex loop's preheader and copies them back on the
         * zero-vertex path, four words of code the original does not have and a different spill slot for each;
         * a volatile read keeps them here, where the original loads them. */
        tri_count = *(volatile unsigned int *)&((RpGeometry *)geometry)->numTriangles;
        triangles = *(AutomapTriangle * volatile *)&geometry->triangles;
        floor->min_x = min_x;
        floor->max_x = max_x;
        floor->min_z = min_y;
        floor->max_z = max_y;
        floor->origin_x = min_x;
        floor->origin_z = min_y;
        floor->cell_width = (max_x - min_x) / 10.0f + 0.5f;
        floor->cell_height = (max_y - min_y) / 10.0f + 0.5f;
        count = 0;
        if (floor->cell_triangles) {
            mem_free_tracked(floor->cell_triangles);
            floor->cell_triangles = 0;
        }
        floor->cell_triangles = mem_alloc_tracked(tri_count * 8);
        for (row = 0; row < 10; row++) {
            for (col = 0; col < 10; col++) {
                RwV2d box_min, box_max;
                int ti;

                box_min.x = floor->origin_x + floor->cell_width * row;
                box_min.y = floor->origin_z + floor->cell_height * col;
                box_max.x = box_min.x + floor->cell_width;
                box_max.y = box_min.y + floor->cell_height;
                floor->cells[row][col].first = count;
                for (ti = 0; ti < tri_count; ti++) {
                    if (automap_tri_box(&floor->vertices[triangles[ti].vertex[0]],
                                        &floor->vertices[triangles[ti].vertex[1]],
                                        &floor->vertices[triangles[ti].vertex[2]], &box_min, &box_max)
                        && count < tri_count * 4) {
                        floor->cell_triangles[count] = ti;
                        count++;
                    }
                }
                floor->cells[row][col].end = count;
            }
        }
        floor->cell_triangles = mem_realloc_tracked(floor->cell_triangles, count * 2);
    }
}
