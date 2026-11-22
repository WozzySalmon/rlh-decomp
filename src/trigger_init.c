/* trigger_init 0x19df10: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Prepares a loaded trigger (verified from the words; roles inferred from the port's notes).
 * Clears its inside flag and its output flag. Without an actor type, per-actor test, sphere radius or region the
 * search sphere is just the trigger's position with radius 0. Otherwise the box of the trigger is built: the
 * sphere's x/z extent (radius x 1.1) around the position when it has a radius, grown over the region's polygon
 * points (x, z); the search centre is the box's middle (y: twice the position's y halved) and the search radius
 * the larger of its half extents in x and z. */
#include "trigger.h"
#include "path.h"

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    o->x = v->x * k;
    o->y = v->y * k;
    o->z = v->z * k;
}

void trigger_init(Trigger *trigger)
{
    RwV3d low;
    RwV3d high;
    Region *region;
    Region *table;
    float *point;
    float scaled;
    float t;
    float t2;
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
    v3_add(&trigger->search_centre, &high, &low);
    v3_scale(&trigger->search_centre, &trigger->search_centre, 0.5f);
    trigger->search_radius =
        (high.x - trigger->search_centre.x) > (high.z - trigger->search_centre.z)
            ? (high.x - trigger->search_centre.x)
            : (high.z - trigger->search_centre.z);
    return;
point_only:
    v3_copy(&trigger->search_centre, &trigger->pos);
    trigger->search_radius = 0.0f;
}
