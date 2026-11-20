/* actor_segment_iterate 0x197a58: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 162 words, original
 * 163; without the clobber the grid-next path reuses the loaded value in v0 instead of reloading it, and the
 * loop's list-walk test moves (4 words shorter there, the rest shifts); 2026-11-20: was a forced match, its empty
 * asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the inlined box helpers read each
 * component into a local before storing (keeping the original's load/multiply/store schedule and its dead first
 * half-vector stores), and an empty asm clobber of v0 makes the grid_next path reload query->current as the
 * original's bnel does.
 * The next actor along a segment search: the zone actor first (once), then the
 * actors of the grid cells around the segment's bounding sphere (radius + 4 after the first call), each kept when
 * actor_segment_test accepts it. Returns 0 when done. */
#include "path.h"
#include "trigger.h"
#include "system.h"

/* Verified: each inline box helper reads its input components into locals before it stores,
 * which is the original's load-then-multiply-then-store schedule and keeps the dead first
 * half vector stores in both inlined copies. */
static __inline__ void box_scale(RwV3d *dst, const RwV3d *src, float k)
{
    float sx = src->x, sy = src->y, sz = src->z;
    dst->x = sx * k;
    dst->y = sy * k;
    dst->z = sz * k;
}

static __inline__ void box_add(RwV3d *dst, const RwV3d *a, const RwV3d *b)
{
    float ax = a->x, ay = a->y, az = a->z;
    float bx = b->x, by = b->y, bz = b->z;
    dst->x = ax + bx;
    dst->y = ay + by;
    dst->z = az + bz;
}

static __inline__ void box_sub(RwV3d *dst, const RwV3d *a, const RwV3d *b)
{
    float ax = a->x, ay = a->y, az = a->z;
    float bx = b->x, by = b->y, bz = b->z;
    dst->x = ax - bx;
    dst->y = ay - by;
    dst->z = az - bz;
}

static __inline__ float box_length(const RwV3d *v)
{
    float x = v->x, y = v->y, z = v->z;
    return sqrtf(x*x + y*y + z*z);
}

static __inline__ void start_grid(SegmentQuery *query, int extra)
{
    RwV3d centre, half, tmp;
    float radius;

    box_scale(&half, &query->from, 0.5f);
    box_scale(&tmp, &query->to, 0.5f);
    box_add(&centre, &half, &tmp);
    box_sub(&half, &query->from, &centre);
    radius = box_length(&half);
    if (extra)
        radius += 4.0f;
    query->current = actor_grid_query_box(radius, &actor_grid, &centre, &query->grid_state);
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
            query->current = actor_grid_next(&actor_grid, &query->grid_state);
    }
    if (query->current != 0) {
        for (;;) {
            if (actor_segment_test(query))
                return query->current;
            query->current = query->current->grid_next;
            if (query->current != 0)
                continue;
            query->current = actor_grid_next(&actor_grid, &query->grid_state);
            if (query->current == 0)
                break;
        }
    }
    return 0;
}