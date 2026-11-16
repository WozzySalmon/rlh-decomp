/* actor_segment_query 0x1944f8: the nearest actor the segment p0 -> p1
 * meets, closer than `limit` (a share of the segment's length): returns it
 * and writes the hit point to `out`, else returns 0. `mode` bits: 1 and 2
 * and 0x20 widen what is skipped (the query's excluded categories), 4 asks
 * for category 0x20 only (else 0xa7), 8 lets water count, 0x10 skips actors
 * with no body or a dead one, 0x40 tests doors and the like by their own
 * state, not by line of sight (read from the disassembly; the meanings are
 * inferred). Actors with flags 0x100000d are skipped (verified). */
#include "path.h"
#include "actor_kind.h"
#include "collision.h"
#include "water.h"

Actor *actor_segment_query(float limit, Actor *ignore, RwV3d *p0, RwV3d *p1, RwV3d *out, unsigned int mode)
{
    SegmentQuery query;
    Actor *result = 0, *actor;
    RwV3d centre, hit;
    float total = vu0_distance(p0, p1);
    unsigned int excluded;
    int far = (mode & 0x40) != 0;
    int kind, group;
    void *body;
    float d;

    segment_query_init(&query, p0, p1);
    segment_query_set_categories(&query, (mode & 4) ? 0x20 : 0xa7);
    if (ignore)
        segment_query_set_ignore(&query, ignore);
    excluded = (mode & 2) == 0;
    if (mode & 1)
        excluded |= 0x40;
    if (mode & 0x20)
        excluded |= 0x100;
    segment_query_set_field_44(&query, excluded);
    query.mode = (mode & 0x10) ? 2 : 0;
    if (far)
        query.mode |= 8;
    while ((actor = actor_segment_iterate(&query)) != 0) {
        if (actor->flags & 0x100000d)
            continue;
        actor_model_center(actor, &centre);
        kind = ACTOR_KIND(actor);
        if (!(far && kind == KIND_DOOR)) {
            if (!collision_line_clear(p0, &centre))
                continue;
            kind = ACTOR_KIND(actor);
        }
        if (!far && (kind == KIND_DOOR || kind == KIND_IRIS_DOOR)) {
            if (OFS(actor, int, 0x190) == 2)
                continue;
        } else if (kind == KIND_WATER) {
            if (OFS(actor, int, 0x1cc) == 2 || OFS(actor, int, 0x174) == 0x62 || !(mode & 8))
                continue;
            if (!water_segment_test(actor, p0, p1, &hit))
                continue;
            d = vu0_distance(p0, &hit) / total;
            if (d < limit) {
                *out = hit;
                limit = d;
                result = actor;
            }
            continue;
        } else {
            if (mode & 0x10) {
                body = ACTOR_BODY(actor);
                if (!body || OFS(body, int, 0x154) < 0)
                    continue;
            }
            if (kind == KIND_INVISIBLE_DOOR) {
                if (far && OFS(actor, int, 0x19c))
                    continue;
            } else if (kind == KIND_DOOR) {
                if (far && OFS(actor, int, 0x1c8) && OFS(actor, int, 0x270) == 2)
                    continue;
            } else {
                if (!actor->anim)
                    continue;
                group = actor->anim->group;
                if (!group)
                    continue;
                if ((unsigned int)(group - 0xa7) < 0x55)
                    continue;
            }
        }
        if (query.fraction < limit) {
            *out = query.hit;
            limit = query.fraction;
            result = actor;
        }
    }
    return result;
}
