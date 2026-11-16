/* scout_pod_offset 0x12b6b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the two vector
 * clears are chained assignments ($f4 gets the float zero and each store is a swc1) where three separate 0.0f
 * statements fold to integer sw zero).
 * For pod slot 0 to 3, the pod's offset from its joint and its rotation in degrees (zeros for any other slot). */
#include "scout.h"

void scout_pod_offset(int slot, RwV3d *offset, RwV3d *rotation)
{
    offset->x = offset->y = offset->z = 0.0f;
    rotation->x = rotation->y = rotation->z = 0.0f;
    switch (slot) {
    case 0:
        offset->x = 0.05f; offset->y = -0.05f; offset->z = 0.15f;
        rotation->x = 90.0f; rotation->y = 0.0f; rotation->z = 90.0f;
        break;
    case 1:
        offset->x = 0.2f; offset->y = -0.05f; offset->z = -0.15f;
        rotation->x = 90.0f; rotation->y = 0.0f; rotation->z = 90.0f;
        break;
    case 2:
        offset->x = -0.4f; offset->y = 0.06f; offset->z = -0.11f;
        rotation->x = 78.0f; rotation->y = 133.0f; rotation->z = -78.0f;
        break;
    case 3:
        offset->x = -0.25f; offset->y = 0.05f; offset->z = 0.11f;
        rotation->x = 78.0f; rotation->y = 133.0f; rotation->z = -78.0f;
        break;
    }
}
