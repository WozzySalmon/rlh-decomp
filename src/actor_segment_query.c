/* actor_segment_query 0x1944f8: byte for byte the original's (match_check.py: MATCH, 2026-11-24).
 * The nearest actor the segment p0 -> p1 meets, closer than `limit` (a share of the segment's length): returns it
 * and writes the hit point to `out`, else returns 0. `mode` bits: 1 and 2 and 0x20 widen what is skipped (the
 * query's excluded categories), 4 asks for category 0x20 only (else 0xa7), 8 lets water count, 0x10 skips actors
 * with no body or a dead one, 0x40 tests doors and the like by their own state, not by line of sight (read from
 * the disassembly; the meanings are inferred). Actors with flags 0x100000d are skipped (verified). */
#include "path.h"
#include "actor_kind.h"
#include "collision.h"
#include "water.h"

Actor *actor_segment_query(Actor *ignore, RwV3d *p0, RwV3d *p1, RwV3d *out, unsigned int mode, float limit)
{
    Actor *result, *actor;
    RwV3d centre, hit;
    float scratch[8] __attribute__((aligned(16)));
    SegmentQuery query;
    float block[8] __attribute__((aligned(16)));
    float total, d;
    unsigned int excluded;
    int far, body_flag;
    int kind, group, query_mode;
    void *body;

    centre.x = p0->x; centre.y = p0->y; centre.z = p0->z;
    hit.x = p1->x; hit.y = p1->y; hit.z = p1->z;
    VU0_DISTANCE_T8(total, scratch, centre, hit);

    segment_query_init(&query, p0, p1);
    result = 0;
    if (!(mode & 4))
        segment_query_set_categories(&query, 167);
    else
        segment_query_set_categories(&query, 32);
    if (ignore)
        segment_query_set_ignore(&query, ignore);
    excluded = 1; if (mode & 2) excluded = 0;
    if (mode & 1)
        excluded |= 0x40;
    if (mode & 0x20)
        excluded |= 0x100;
    segment_query_set_field_44(&query, excluded);
    far = mode & 0x40;
    body_flag = mode & 0x10;
    query_mode = 2;
    if (!body_flag)
        query_mode = 0;
    if (far)
        query_mode |= 8;
    query.mode = query_mode;
    while ((actor = actor_segment_iterate(&query)) != 0) {
        if (actor->flags & 0x100000d)
            continue;
        actor_model_center(actor, &centre);
        if (!far || ACTOR_KIND(actor) != KIND_DOOR) {
            if (!collision_line_clear(p0, &centre))
                continue;
        }
        kind = ACTOR_KIND(actor);
        if (!far && (kind == KIND_DOOR || kind == KIND_IRIS_DOOR)) {
            if (OFS(actor, int, 0x190) == 2)
                continue;
        } else if (kind == KIND_WATER) {
            char *data = ACTOR_DATA(actor);
            if (OFS(data, int, 0x64) == 2 || OFS(data, int, 0xc) == 0x62 || !(mode & 8))
                continue;
            {
                int ok;
                /* nudge: do/while(0) lifts p0's loop weight so p0 takes s1 and block s2 as in the original */
                do { ok = water_segment_test(actor, p0, p1, &hit); } while (0);
                if (!ok)
                    continue;
            }
            {
                float dd;
                float *v = block;

                ((RwV3d *)scratch)->x = p0->x;
                ((RwV3d *)scratch)->y = p0->y;
                ((RwV3d *)scratch)->z = p0->z;
                ((RwV3d *)(scratch + 4))->x = hit.x;
                ((RwV3d *)(scratch + 4))->y = hit.y;
                ((RwV3d *)(scratch + 4))->z = hit.z;
                block[0] = scratch[0]; v[1] = scratch[1]; v[2] = scratch[2];
                v[4] = scratch[4]; v[5] = scratch[5]; v[6] = scratch[6];
                VU0_DISTANCE_T8_ASM(dd, v, block + 4);
                d = dd / total;
            }
            if (d < limit) {
                float ox, oy, oz;
                limit = d;
                ox = hit.x; oy = hit.y; oz = hit.z;
                result = actor;
                out->x = ox; out->y = oy; out->z = oz;
            }
            continue;
        } else {
            if (body_flag) {
                body = ACTOR_BODY(actor);
                if (!body || OFS(body, int, 0x154) < 0)
                    continue;
            }
            if (kind == KIND_INVISIBLE_DOOR) {
                struct DoorData { char pad[0x34]; int flag; } *d = (struct DoorData *)ACTOR_DATA(actor);
                if (far && d->flag)
                    continue;
            } else if (kind == KIND_DOOR) {
                struct DoorData2 { char pad[0x60]; int flag; } *d2 = (struct DoorData2 *)ACTOR_DATA(actor);
                if (far && d2->flag && OFS(actor, int, 0x270) == 2)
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
        {
        float fraction = query.fraction;  /* the original leaves this load out of the range test's delay slot */
        if (fraction < limit) {
            float hx, hy, hz;
            hx = query.hit.x; hy = query.hit.y; hz = query.hit.z;
            limit = fraction;
            result = actor;
            /* nudge: writing block before out stops jump2 from cross-jumping out's stores with water's */
            block[0] = hx; block[1] = hy; block[2] = hz;
            out->x = hx; out->y = hy; out->z = hz;
        }
        }
    }
    return result;
}
