/* collision_world_triangle_walls 0x1a2ea8: the sweep's triangle callback (collision_sweep_world's query in `data`). A vertical triangle (|normal.y| < 0.001) adds the wall segment where it meets the query's height band. A steeper-than-walkable one (|normal.y| < 0.6, or 0.5 when the query's flag is set) is clipped to the band and each of its edges whose line crosses the sweep's circle adds a wall segment. Either way, when it counted, the nearest hit so far (fraction, normal) is updated. Always returns the triangle. */
#include "collision.h"

typedef struct WorldTriangle {
    RwV3d normal;                /* +0x00 the triangle's vector (verified: the callback copies it as the hit) */
    char unknown_0c[0x10];
    RwV3d *vertex[3];            /* +0x1c pointers to the three corners (verified) */
} WorldTriangle;

void *collision_world_triangle_walls(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    WorldTriangle *tri = triangle;
    SweepQuery *q = data;
    float corners[3][4];
    float p[2][4];
    float poly[40][4];
    int count;
    float threshold = 0.6f;
    float ny;
    int counted = 0;
    int i;
    XzPoint prev, cur, a, b;
    RwV3d last;

    corners[0][0] = tri->vertex[0]->x; corners[0][1] = tri->vertex[0]->y; corners[0][2] = tri->vertex[0]->z;
    corners[1][0] = tri->vertex[1]->x; corners[1][1] = tri->vertex[1]->y; corners[1][2] = tri->vertex[1]->z;
    corners[2][0] = tri->vertex[2]->x; corners[2][1] = tri->vertex[2]->y; corners[2][2] = tri->vertex[2]->z;
    if (q->flag)
        threshold = 0.5f;
    ny = tri->normal.y;
    if ((ny >= 0.0f ? ny : -ny) < 0.001f) {
        if (collision_clip_polygon_band_alt(&corners[0][0], 3, q->low, q->high, &p[0][0], &p[1][0]) > 0) {
            counted = 1;
            a.x = p[0][0]; a.z = p[0][2];
            b.x = p[1][0]; b.z = p[1][2];
            wall_list_add(q->walls, &a, &b);
        }
    } else {
        ny = tri->normal.y;
        if ((ny >= 0.0f ? ny : -ny) < threshold) {
            if (collision_clip_polygon_band(corners, 3, poly, &count, q->low, q->high) > 0) {
                last.x = poly[count - 1][0]; last.y = poly[count - 1][1]; last.z = poly[count - 1][2];
                prev.x = poly[count - 1][0]; prev.z = poly[count - 1][2];
                for (i = 0; i < count; i++) {
                    RwV3d point;

                    point.x = poly[i][0]; point.y = poly[i][1]; point.z = poly[i][2];
                    cur.x = poly[i][0]; cur.z = poly[i][2];
                    /* The first point is always the polygon's last corner, never the previous one (verified: the original's operands). */
                    if (collision_circle_crosses_segment(&last, &point, &q->from, q->radius))
                        wall_list_add(q->walls, &prev, &cur);
                    prev = cur;
                }
                counted = 1;
            }
        }
    }
    if (counted && distance < q->best && distance >= 0.0f) {
        q->best = distance;
        q->hit.x = tri->normal.x;
        q->hit.y = tri->normal.y;
        q->hit.z = tri->normal.z;
    }
    return triangle;
}
