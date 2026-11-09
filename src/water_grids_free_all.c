/* water_grids_free_all 0x1e4630: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * When the grid table has been initialised, frees grids 1 to 64 and clears the initialised flag (verified: disassembly). */
#include "water.h"

OWN(0x41092c, int water_grids_ready);   /* the grid table has been cleared (see water_grids_init) */

void water_grids_free_all(void)
{
    int i;

    if (water_grids_ready) {
        for (i = 0; i < WATER_GRID_SLOTS; i++)
            water_grid_free(i + 1);
        water_grids_ready = 0;
    }
}
