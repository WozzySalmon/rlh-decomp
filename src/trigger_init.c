/* trigger_init 0x19df10: UNCHECKED (match_check.py: NO MATCH, 71 words differ, ours 150 words, original 149; the logic and nearly every instruction are the same: the float registers of the polygon loop are numbered differently (the original's loop counter is a1 and the search-centre pointer a0, ours the reverse) and the tail's stores are ordered differently). prepares a loaded trigger (verified from the words; roles inferred from the port's notes).
 * Clears its inside flag and its output flag. Without an actor type, per-actor test, sphere radius or region the
 * search sphere is just the trigger's position with radius 0. Otherwise the box of the trigger is built: the
 * sphere's x/z extent (radius x 1.1) around the position when it has a radius, grown over the region's polygon
 * points (x, z); the search centre is the box's middle (y: twice the position's y halved) and the search radius
 * the larger of its half extents in x and z. */
#include "trigger.h"
#include "path.h"

void trigger_init(Trigger *trigger)
{
    RwV3d low;
    RwV3d high;
    Region *region;
    float *point;
    RwV3d *centre;
    float scaled;
    float x;
    float z;
    unsigned int i;
    unsigned int n;

    trigger->inside = 0;
    trigger_set(trigger->output, 0);
    if (trigger->actor_type == 0 && trigger->each_actor == 0)
        goto point_only;
    if (trigger->radius == 0.0f && trigger->region == 0)
        goto point_only;
    low.x = 999999.0f;
    low.y = trigger->pos.y;
    low.z = 999999.0f;
    high.x = -999999.0f;
    high.y = trigger->pos.y;
    high.z = -999999.0f;
    if (trigger->radius != 0.0f) {
        scaled = trigger->radius * 1.1f;
        low.x = trigger->pos.x - scaled;
        low.z = trigger->pos.z - scaled;
        high.x = trigger->pos.x + scaled;
        high.z = trigger->pos.z + scaled;
    }
    if (trigger->region != 0) {
        region = &region_table[trigger->region];
        n = region->point_count;
        point = region->points;
        for (i = 0; i < n; i++, point += 2) {
            low.x = low.x < point[0] ? low.x : point[0];
            z = point[1];
            if (low.z < z)
                z = low.z;
            low.z = z;
            x = point[0];
            if (x < high.x)
                x = high.x;
            high.x = x;
            z = point[1];
            if (z < high.z)
                z = high.z;
            high.z = z;
        }
    }
    centre = &trigger->search_centre;
    trigger->search_centre.x = high.x + low.x;
    centre->y = high.y + low.y;
    centre->z = high.z + low.z;
    trigger->search_centre.x = trigger->search_centre.x * 0.5f;
    centre->y = centre->y * 0.5f;
    centre->z = centre->z * 0.5f;
    x = high.x - trigger->search_centre.x;
    z = high.z - trigger->search_centre.z;
    if (z < x)
        z = x;
    trigger->search_radius = z;
    return;
point_only:
    centre = &trigger->search_centre;
    trigger->search_centre.x = trigger->pos.x;
    centre->y = trigger->pos.y;
    centre->z = trigger->pos.z;
    trigger->search_radius = 0.0f;
}
