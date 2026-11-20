/* water_add_ripple 0x1e4150: byte for byte the original's (match_check.py: MATCH, 2026-11-20, written from the
 * disassembly).
 * Adds a ripple of the given strength to a water grid at a point (relative to the
 * water). A cylinder grid raises the height of its nearest point by strength times (1 - d) for each of the four
 * smallest squared distances d under 1; a plane grid spreads it over the four points of the cell the point falls
 * in, weighted by sqrt of the offsets (verified). Clears the grid's at-rest flag. Returns nothing (verified: the
 * original never sets v0, and no caller reads it).
 * Matches the original (match_check.py). Its shape, from the disassembly: the slot is the argument decremented in
 * place; the cylinder's loop and the plane's last four updates index the grid afresh (WATER_GRID, the original's
 * multiply each time), the rest goes through `grid`; a point's address is an int sum with the multiply first (the
 * original's operand order); both square-root weights are if / else. */
#include "water.h"

/* A grid by its slot, written where the original indexes the grid again (inferred). */
#define WATER_GRID(i) (&water_grids[i])

void water_add_ripple(int grid_index, RwV3d *relative_position, float strength)
{
    WaterGrid *grid;
    int g;

    grid_index--;
    if ((unsigned int)grid_index >= WATER_GRID_SLOTS)
        return;
    grid = &water_grids[grid_index];
    if (grid->used == 0)
        return;
    g = grid_index;
    if (grid->shape == 1) {
        float d1 = 32768.0f, d2 = 32768.0f, d3 = 32768.0f, d4 = 32768.0f;
        int nearest = 0;
        int i;

        for (i = 0; i < WATER_GRID(g)->vertex_count; i++) {
            RwV3d *p = (RwV3d *)(i * 16 + (int)WATER_GRID(g)->positions);
            float dx = p->x - relative_position->x;
            float dy = p->y - relative_position->y;
            float dz = p->z - relative_position->z;
            float d = dx * dx + dy * dy + dz * dz;

            if (d < d1) { d4 = d3; nearest = i; d3 = d2; d2 = d1; d1 = d; }
            else if (d < d2) { d4 = d3; d3 = d2; d2 = d; }
            else if (d < d3) { d4 = d3; d3 = d; }
            else if (d < d4) { d4 = d; }
        }
        WATER_GRID(g)->at_rest = 0;
        if (d1 < 1.0f) WATER_GRID(g)->heights[nearest] += strength * (1.0f - d1);
        if (d2 < 1.0f) WATER_GRID(g)->heights[nearest] += strength * (1.0f - d2);
        if (d3 < 1.0f) WATER_GRID(g)->heights[nearest] += strength * (1.0f - d3);
        if (d4 < 1.0f) WATER_GRID(g)->heights[nearest] += strength * (1.0f - d4);
    } else {
        float u, v, fu, fv, a, b, s0, s1, w2, w3;
        int row, col, row1, col1;
        float *heights = grid->heights;

        u = segment_param(&WATER_GRID(g)->corner_a, &WATER_GRID(g)->corner_b, relative_position);
        if (u < 0.0f || u > 1.0f)
            return;
        v = segment_param(&WATER_GRID(g)->corner_a, &WATER_GRID(g)->corner_c, relative_position);
        if (v < 0.0f || v > 1.0f)
            return;
        grid->at_rest = 0;
        u = u * (float)(grid->columns - 1);
        v = v * (float)(grid->rows - 1);
        row = (int)v;
        col = (int)u;
        row1 = row + 1;
        col1 = col + 1;
        fv = v - (float)row;
        fu = u - (float)col;
        a = 1.0f - fv;
        a = a * a;
        b = 1.0f - fu;
        s0 = vu0_sqrt(b * b + a);
        s1 = vu0_sqrt(fu * fu + a);
        if (s1 < 1.0f)
            w3 = vu0_sqrt(1.0f - s1 * s1);
        else
            w3 = 0.0f;
        if (s0 < 1.0f)
            w2 = vu0_sqrt(1.0f - s0 * s0);
        else
            w2 = 0.0f;
        heights[col + row * WATER_GRID(g)->columns] += strength * s0;
        heights[col + row1 * WATER_GRID(g)->columns] += strength * s1;
        heights[col1 + row * WATER_GRID(g)->columns] += strength * w3;
        heights[col1 + row1 * WATER_GRID(g)->columns] += strength * w2;
    }
}
