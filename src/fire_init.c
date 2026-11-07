/* fire_init 0x1b0530: sets up a fire. With a region (FIRE_REGION) it takes the bounding box of the region's polygon points and stores the box's middle in FIRE_REGION_CENTRE and the distance from there to the box's far corner in FIRE_REGION_RADIUS. The original writes its box as (x, z, z) and keeps the box's z in both the y and z words of the centre (verified from the disassembly: the y minimum and maximum are fed with the points' z as well); the arithmetic is copied as it is. Then clears the flags and the burn time (verified). */
#include "fire.h"
#include "path.h"

void fire_init(Actor *actor)
{
    if (FIRE_REGION(actor)) {
        Region *region = &region_table[FIRE_REGION(actor)];
        unsigned int count = region->point_count;
        float *point = region->points;
        float min_x = 999999.0f, min_y = 999999.0f, min_z = 999999.0f;
        float max_x = -999999.0f, max_y = -999999.0f, max_z = -999999.0f;
        unsigned int i;
        RwV3d *centre = &FIRE_REGION_CENTRE(actor);

        for (i = 0; i < count; i++, point += 2) {
            min_x = point[0] > min_x ? min_x : point[0];
            min_y = point[1] > min_y ? min_y : point[1];
            min_z = point[1] > min_z ? min_z : point[1];
            max_x = max_x < point[0] ? point[0] : max_x;
            max_y = max_y < point[1] ? point[1] : max_y;
            max_z = max_z < point[1] ? point[1] : max_z;
        }
        centre->x = max_x + min_x;
        centre->y = max_y + min_y;
        centre->z = max_z + min_z;
        centre->x = centre->x * 0.5f;
        centre->y = centre->y * 0.5f;
        centre->z = centre->z * 0.5f;
        FIRE_REGION_RADIUS(actor) = vu0_sqrt((max_x - centre->x) * (max_x - centre->x) + (max_z - centre->z) * (max_z - centre->z));
    }
    FIRE_FLAGS(actor) = 0;
    FIRE_BURN_TIME(actor) = 0;
}
