/* particle_atlas_cell 0x1bce80: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * The texture coordinates, as a fraction of the image, of one cell of the effects'
 * atlas: the cell is a row-major index into a grid eight cells wide, so u is the column and v the row, each
 * divided by 8 (0.125). The cell index divides and takes its remainder the C way, rounding toward zero
 * (verified: the movn/7, sra 3 and the subtraction that give /8 and %8). Called by flashes_draw for each
 * particle it draws (verified: its one call), which adds these to the corner offsets.
 * The cell of a negative index comes out negative too (the original does not mask it). */
#include "burst.h"

void particle_atlas_cell(int cell, float *u, float *v)
{
    int row = cell / 8;
    int col = cell % 8;

    *u = col * 0.125f;
    *v = row * 0.125f;
}
