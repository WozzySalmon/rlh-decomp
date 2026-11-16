/* water_add_ripple 0x1e4150: adds a ripple of the given strength to a water grid at a point (relative to the
 * water). A cylinder grid raises the height of its nearest point by strength times (1 - d) for each of the four
 * smallest squared distances d under 1; a plane grid spreads it over the four points of the cell the point falls
 * in, weighted by sqrt of the offsets (verified). Clears the grid's at-rest flag. */
#include "water.h"

int water_add_ripple(int grid_index, RwV3d *relative_position, float strength)
{
    WaterGrid *grid;
    float *heights;

    if ((unsigned int)(grid_index - 1) >= WATER_GRID_SLOTS)
        return 0;
    grid = &water_grids[grid_index - 1];
    if (grid->used == 0)
        return 0;
    if (grid->shape == 1) {
        float d1 = 32768.0f, d2 = 32768.0f, d3 = 32768.0f, d4 = 32768.0f;
        int nearest = 0;
        int i;

        for (i = 0; i < grid->vertex_count; i++) {
            RwV3d *p = (RwV3d *)((char *)grid->positions + i * 16);
            float dx = p->x - relative_position->x;
            float dy = p->y - relative_position->y;
            float dz = p->z - relative_position->z;
            float d = dx * dx + dy * dy + dz * dz;

            if (d < d1) { d4 = d3; nearest = i; d3 = d2; d2 = d1; d1 = d; }
            else if (d < d2) { d4 = d3; d3 = d2; d2 = d; }
            else if (d < d3) { d4 = d3; d3 = d; }
            else if (d < d4) { d4 = d; }
        }
        grid->at_rest = 0;
        if (d1 < 1.0f) grid->heights[nearest] += strength * (1.0f - d1);
        if (d2 < 1.0f) grid->heights[nearest] += strength * (1.0f - d2);
        if (d3 < 1.0f) grid->heights[nearest] += strength * (1.0f - d3);
        if (d4 < 1.0f) grid->heights[nearest] += strength * (1.0f - d4);
    } else {
        float u, v, fu, fv, a, b, s0, s1, w2, w3;
        int row, col;

        heights = grid->heights;
        u = segment_param(&grid->corner_a, &grid->corner_b, relative_position);
        if (u < 0.0f || u > 1.0f)
            return 0;
        v = segment_param(&grid->corner_a, &grid->corner_c, relative_position);
        if (v < 0.0f || v > 1.0f)
            return 0;
        grid->at_rest = 0;
        v = v * (float)(grid->rows - 1);
        u = u * (float)(grid->columns - 1);
        row = (int)v;
        col = (int)u;
        fu = u - (float)col;
        fv = v - (float)row;
        a = 1.0f - fv;
        a = a * a;
        b = 1.0f - fu;
        s0 = vu0_sqrt(b * b + a);
        s1 = vu0_sqrt(fu * fu + a);
        w3 = 0.0f;
        if (s1 < 1.0f)
            w3 = vu0_sqrt(1.0f - s1 * s1);
        w2 = 0.0f;
        if (s0 < 1.0f)
            w2 = vu0_sqrt(1.0f - s0 * s0);
        heights[col + row * grid->columns] += strength * s0;
        heights[col + (row + 1) * grid->columns] += strength * s1;
        heights[(col + 1) + row * grid->columns] += strength * w3;
        heights[(col + 1) + (row + 1) * grid->columns] += strength * w2;
    }
    return 0;
}
