/* fog_set_range 0x1d1970: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Stores the fog's near and far distances. */
#include "screenfx.h"
OWN(0x410638, float fog_near);   /* reached gp-relative in the original (own_fix.py) */

void fog_set_range(float near_distance, float far_distance)
{
    fog_near = near_distance;
    fog_far = far_distance;
}
