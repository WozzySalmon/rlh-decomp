/* actor_segment_iterate 0x197a58: the next actor along a segment search: the zone actor first (once), then the
 * actors of the grid cells around the segment's bounding sphere (radius + 4 after the first call), each kept when
 * actor_segment_test accepts it. Returns 0 when done. */
#include "path.h"
#include "trigger.h"
#include "system.h"

static void start_grid(SegmentQuery *query, int extra)
{
    RwV3d centre, half, tmp;
    float radius;

    centre.x = query->from.x * 0.5f + query->to.x * 0.5f;
    centre.y = query->from.y * 0.5f + query->to.y * 0.5f;
    centre.z = query->from.z * 0.5f + query->to.z * 0.5f;
    half.x = query->from.x - centre.x;
    half.y = query->from.y - centre.y;
    half.z = query->from.z - centre.z;
    (void)tmp;
    radius = fpu_sqrt(half.x * half.x + half.y * half.y + half.z * half.z);
    if (extra)
        radius += 4.0f;
    query->current = actor_grid_query_box(radius, &actor_grid, &centre, (void *)((char *)query + 0x70));
}

void *actor_segment_iterate(SegmentQuery *query)
{
    if (query->current == 0) {
        if (query->done == 0 && trigger_zone_actor != 0) {
            query->current = trigger_zone_actor;
            if (actor_segment_test(query)) {
                query->current = 0;
                query->done = 1;
                return trigger_zone_actor;
            }
            start_grid(query, 0);
        } else {
            start_grid(query, 1);
        }
    } else {
        query->current = query->current->grid_next;
        if (query->current == 0)
            query->current = actor_grid_next(&actor_grid, (void *)((char *)query + 0x70));
    }
    if (query->current == 0)
        return 0;
    for (;;) {
        if (actor_segment_test(query))
            return query->current;
        query->current = query->current->grid_next;
        if (query->current != 0)
            continue;
        query->current = actor_grid_next(&actor_grid, (void *)((char *)query + 0x70));
        if (query->current == 0)
            return 0;
    }
}
