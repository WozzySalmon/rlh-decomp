/* trigger_init 0x19df10: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the join's centre-pointer clobber sits after the halving stores, region_table's base and the reused region pointer give each tail its original address register).
 * prepares a loaded trigger (verified from the words; roles inferred from the port's notes).
 * Clears its inside flag and its output flag. Without an actor type, per-actor test, sphere radius or region the
 * search sphere is just the trigger's position with radius 0. Otherwise the box of the trigger is built: the
 * sphere's x/z extent (radius x 1.1) around the position when it has a radius, grown over the region's polygon
 * points (x, z); the search centre is the box's middle (y: twice the position's y halved) and the search radius
 * the larger of its half extents in x and z.
 * The loop counter is pinned to $5 (a1) because the original's counter is a1 and its search-centre pointer a0;
 * no plain local gave that assignment (with the pin every other instruction of the loop is the original's).
 */
#include "trigger.h"
#include "path.h"

void trigger_init(Trigger *trigger)
{
    RwV3d low;
    RwV3d high;
    Region *region;
    register Region *table asm("$2"); /* nudge: keep region_table's base in v0, as the original has it */
    float *point;
    RwV3d *centre;
    float scaled;
    register float x asm("$f3");   /* nudge: the original's x is in $f3 */
    register float z asm("$f0");   /* nudge: the original's z is in $f0 */
    float t;
    float t2;
    register unsigned int i asm("$5");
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
        table = region_table;
        region = &table[trigger->region];
        n = region->point_count;
        point = region->points;
        for (i = 0; i < n; i++, point += 2) {
            low.x = low.x < point[0] ? low.x : point[0];
            low.z = low.z < point[1] ? low.z : point[1];
            t = point[0];
            if (t < high.x)
                t = high.x;
            high.x = t;
            t2 = point[1];
            if (t2 < high.z)
                t2 = high.z;
            high.z = t2;
        }
    }
    centre = &trigger->search_centre;
    centre->x = high.x + low.x;
    centre->y = high.y + low.y;
    centre->z = high.z + low.z;
    centre->x = centre->x * 0.5f;
    centre->y = centre->y * 0.5f;
    centre->z = centre->z * 0.5f;
    /* nudge: stop cse2 from giving the join's centre pointer a second register */
    asm volatile("" ::: "$2", "$3");
    x = high.x;
    x = x - trigger->search_centre.x;
    z = high.z;
    z = z - trigger->search_centre.z;
    if (z < x)
        z = x;
    trigger->search_radius = z;
    return;
point_only:
    /* nudge: a second view of the same address keeps the point-only stores off a0 */
    centre = &trigger->search_centre; region = (Region *)centre;
    trigger->search_centre.x = trigger->pos.x;
    ((RwV3d *)region)->y = trigger->pos.y;
    ((RwV3d *)region)->z = trigger->pos.z;
    trigger->search_radius = 0.0f;
}
