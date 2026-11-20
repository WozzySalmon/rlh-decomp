/* water_ripple_mesh 0x1e2778: UNCHECKED (match_check.py: NO MATCH, 61 words differ, ours 190 words, original 190;
 * the loop's grid pointer leaves s2 and the grid copy goes, so s0 and s1 swap and the count load takes another
 * register through the function; 2026-11-20: was a forced match, its register pin and two empty asms dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: match_check.py: MATCH, 190 words, 7 addresses right,
 * 2026-11-14, with empty-asm nudges: the loop's grid pointer copied into $18, the count read in $2.
 * Rewrites the texture coordinates of a water grid's model: uv mode 1 gives every point (0.5, 0.5), mode 2 the
 * grid normal's (x, z) plus the layer's scale times the point's (column / columns, row / rows). */
#include "water.h"
#include "model.h"
#include "water_mesh.h"

void water_ripple_mesh(int grid_index, void *model)
{
    RwV3d n;
    RwV3d eye;
    float t[4] __attribute__((aligned(16)));
    RwV3d dir;
    RwV3d view;
    RwV3d point;
    WaterGrid *grid;
    WaterGrid *g;
    RwV3d *normal;
    WaterMeshAtomic *atomic;
    WaterMeshGeometry *geometry;
    RwV3d *positions;
    float *uvs;
    float *uv;
    float k;
    float len;
    int i;

    eye.x = game_camera.eye.x;
    eye.y = game_camera.eye.y;
    eye.z = game_camera.eye.z;
    grid_index = grid_index - 1;
    if ((unsigned int)grid_index >= WATER_GRID_SLOTS)
        return;
    grid = &water_grids[grid_index];
    if (grid->used == 0)
        return;
    normal = &water_grids[grid_index].normal;
    n.x = normal->x;
    n.y = normal->y;
    n.z = normal->z;
    {   /* the unit normal, by vrsqrt on VU0 (verified) */
        float *pv;
        pv = t;
        t[0] = n.x; pv[1] = n.y; pv[2] = n.z;
        __asm__ __volatile__(
            "lqc2 $vf5, 0(%2)\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vrsqrt Q, $vf0w, $vf4x\n\t"
            "vwaitq\n\t"
            "vmulq.xyz $vf5, $vf5, Q\n\t"
            "vnop\n\t"
            "sqc2 $vf5, 0(%2)"
            : "=m"(*(Vec4f *)pv) : "0"(*(Vec4f *)pv), "r"(pv));
        n.x = t[0]; n.y = pv[1]; n.z = pv[2];
    }
    atomic = model_first_atomic(model);
    geometry = atomic->geometry;
    positions = geometry->morph->vertices;
    uvs = geometry->uvs;
    if (uvs == 0)
        return;
    RpGeometryLock(geometry, 0x16);
    if (grid->vertex_count > 0) {
        i = 0;
        g = grid;
        uv = uvs;
        do {
            WaterLayer *layer = g->layers;

            if (layer->uv_mode == 1) {
                /* The original computes the view ray reflected in the normal here and
                 * discards it (it only writes dead stack; inferred). */
                point.x = positions[i].x;
                point.y = positions[i].y;
                point.z = positions[i].z;
                view.x = eye.x - point.x;
                view.y = eye.y - point.y;
                view.z = eye.z - point.z;
                dir.x = view.x;
                dir.y = view.y;
                dir.z = view.z;
                k = (view.x * n.x + view.y * n.y + view.z * n.z) * 2.0f;
                t[0] = view.x - k * n.x;
                t[1] = view.y - k * n.y;
                t[2] = view.z - k * n.z;
                len = sqrtf(t[0] * t[0] + t[1] * t[1] + t[2] * t[2]);
                t[0] /= len;
                t[1] /= len;
                t[2] /= len;
                uv[0] = 0.5f;
                uv[1] = 0.5f;
            } else if (layer->uv_mode == 2) {
                float u = (float)(i % g->columns) / (float)g->columns;
                float v = (float)(i / g->columns) / (float)g->rows;

                if (uvs != 0) {   /* as the original writes it: uvs is never 0 here */
                    uv[0] = n.x + layer->uv_scale * u;
                    uv[1] = n.z + layer->uv_scale * v;
                }
            }
            i++;
            uv += 2;
        } while (i < g->vertex_count);
    }
    RpGeometryUnlock(geometry);
}
