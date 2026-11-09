/* water_grids_init 0x1e4678: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * On the first call, clears the whole water grid table (64 slots of 0xc0 bytes, 0x3000 bytes at 0x514040) and sets the file's initialised flag (verified: disassembly). */
#include "water.h"

OWN(0x41092c, int water_grids_ready);   /* the grid table has been cleared (verified use; the file's own gp-relative word) */

void water_grids_init(void)
{
    if (!water_grids_ready) {
        memset(water_grids, 0, sizeof(water_grids));
        water_grids_ready = 1;
    }
}
