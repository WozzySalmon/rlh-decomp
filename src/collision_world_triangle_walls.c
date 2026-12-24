/* collision_world_triangle_walls 0x1a2ea8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, one
 * variable holds two values, as in the original (found by a merge scan)).
 * The forced match's notes: the corner fill is
 * plain field stores (load/store pairs, not batched loads) with one float temporary pinned to $f1, q->flag is read
 * into a local before it, the last-row clip read is indexed off poly, and the xz copy loads both components before
 * storing them.
 * The sweep's triangle callback (collision_sweep_world's query in `data`). A vertical triangle (|normal.y| <
 * 0.001) adds the wall segment where it meets the query's height band. A steeper-than-walkable one (|normal.y| <
 * 0.6, or 0.5 when the query's flag is set) is clipped to the band and each of its edges whose line crosses the
 * sweep's circle adds a wall segment. Either way, when it counted, the nearest hit so far (fraction, normal) is
 * updated. Always returns the triangle. */
#include "collision.h"

/* the original computes each magnitude through a helper it inlines twice (a branch, not abs.s: verified) */
static __inline__ float abs_y(float v)
{
    return v >= 0.0f ? v : -v;
}

static __inline__ void point_from_row(RwV3d *pt, float *row)
{
    pt->x = row[0]; pt->y = row[1]; pt->z = row[2];
}

static __inline__ void xz_from_row(XzPoint *xz, float *row)
{
    float x = row[0];
    float z = row[2];
    xz->z = z;
    xz->x = x;
}

static __inline__ void vec_to_vec(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x; dst->y = src->y; dst->z = src->z;
}

void *collision_world_triangle_walls(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    WorldTriangle *tri = triangle;
    float *cp;
    SweepQuery *q = data;
    float corners[3][4];
    RwV3d last, point;
    XzPoint prev, next;
    float threshold = 0.6f;
    int counted;
    float ny;   /* also the corner copies' second temporary: one variable for both, as in the original (inferred) */
    int i;
    int n;
    RwV3d *v0;
    RwV3d *v1;
    RwV3d *v2;
    float t0;
    int flag;

    flag = q->flag;
    v0 = tri->vertex[0]; v1 = tri->vertex[1]; v2 = tri->vertex[2];
    t0 = v0->x; corners[0][0] = t0; ny = v0->y; corners[0][1] = ny; t0 = v0->z; corners[0][2] = t0;
    cp = &corners[1][0];
    ny = v1->x; corners[1][0] = ny; t0 = v1->y; cp[1] = t0; ny = v1->z; cp[2] = ny;
    cp = &corners[2][0];
    t0 = v2->x; corners[2][0] = t0; ny = v2->y; cp[1] = ny; t0 = v2->z; cp[2] = t0;
    cp = &last.x;
    if (flag)
        threshold = 0.5f;
    counted = 0;
    ny = tri->normal.y;
    if (abs_y(ny) < 0.001f) {
        if (collision_clip_polygon_band_alt((PaddedV3 *)corners, 3, q->low, q->high, (RwV3d *)cp, (RwV3d *)&point) > 0) {
            counted = 1;
            prev.x = last.x; prev.z = last.z;
            next.x = point.x; next.z = point.z;
            wall_list_add(q->walls, &prev, &next);
        }
    } else if (abs_y(ny) < threshold) {
        float poly[40][4];
        XzPoint cur, at;
        int count;

        for (n = 39; n != -1; n--)
            ;
        if (collision_clip_polygon_band((PaddedV3 *)corners, 3, (PaddedV3 *)poly, &count, q->low, q->high) > 0) {
            point_from_row(&last, &poly[count - 1][0]);
            xz_from_row(&prev, &poly[count - 1][0]);
            for (i = 0; i < count; i++) {
                point_from_row(&point, &poly[i][0]);
                xz_from_row(&at, &poly[i][0]);
                cur = at;
                if (collision_circle_crosses_segment((RwV3d *)cp, &point, &q->from, q->radius))
                    wall_list_add(q->walls, &prev, &cur);
                prev = cur;
            }
            counted = 1;
        }
    }
    if (counted && distance < q->best && distance >= 0.0f) {
        q->best = distance;
        last.x = tri->normal.x;
        last.y = tri->normal.y;
        last.z = tri->normal.z;
        vec_to_vec(&q->hit, &last);
    }
    return triangle;
}
