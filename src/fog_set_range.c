/* fog_set_range 0x1d1970: stores the fog's near and far distances. */
#include "screenfx.h"

void fog_set_range(float near_distance, float far_distance)
{
    fog_near = near_distance;
    fog_far = far_distance;
}
