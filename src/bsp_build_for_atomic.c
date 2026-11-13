/* bsp_build_for_atomic 0x188c20: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Records the sector it is given in the build record, has bsp_build_from_geometry
 * build that sector's meshes into the record's translucent tree, and returns the sector so the world walk goes on
 * (the RenderWare ForAll convention; verified: it returns its first argument). */
#include "bsp.h"

void *bsp_build_for_atomic(void *sector, BspBuild *data)
{
    data->geometry = sector;
    RpWorldSectorForAllMeshes(sector, bsp_build_from_geometry, data);
    return sector;
}
