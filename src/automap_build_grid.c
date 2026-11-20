/* automap_build_grid 0x165d68: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 223 words, original 223;
 * the triangle pointer and the vertex limit swap registers (ours a1 and a2, the original a2 and a1), and three
 * float stores of the bounds are scheduled around the slot store in another order; 2026-11-20: was a forced match,
 * its two register pins and empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the
 * triangle pointer is pinned to a2 and stored through slot after seven bounds/cell-width stores written as
 * volatile float views (one no-op asm holds the store there).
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
        /* nudge: the original reads the table into a2 and stores it to its stack slot after the bounds
         * stores. Its last use here is before the free call, so a caller-saved pin is safe. */
        AutomapTriangle *triangles;
        AutomapTriangle *slot;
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
            int vlimit;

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
        /* nudge: these seven volatile spellings give the stores the alias sets that put the pointer store
         * after them, as in the original. They store the same words and add no instructions. */
        *(volatile float *)&floor->min_x = min_x;
        *(volatile float *)&floor->max_x = max_x;
        *(volatile float *)&floor->min_z = min_y;
        *(volatile float *)&floor->max_z = max_y;
        *(volatile float *)&floor->origin_x = min_x;
        *(volatile float *)&floor->origin_z = min_y;
        *(volatile float *)&floor->cell_width = (max_x - min_x) / 10.0f + 0.5f;
        floor->cell_height = (max_y - min_y) / 10.0f + 0.5f;
        count = 0;
        /* nudge: the tied asm emits no instruction; it feeds the store written just after it from the same
         * value, which keeps that store at the original's place in the schedule. */
        slot = triangles;
        slot = triangles;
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
                    if (automap_tri_box(&floor->vertices[slot[ti].vertex[0]],
                                        &floor->vertices[slot[ti].vertex[1]],
                                        &floor->vertices[slot[ti].vertex[2]], &box_min, &box_max)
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
