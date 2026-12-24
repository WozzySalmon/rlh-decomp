/* water_ripple_mesh 0x1e2778: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is written
 * plainly, a for loop that reaches the grid as (water_grids + grid_index)-> throughout).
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
    RwV3d *normal;
    WaterMeshAtomic *atomic;
    WaterMeshGeometry *geometry;
    RwV3d *positions;
    float *uvs;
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
    for (i = 0; i < (water_grids + grid_index)->vertex_count; i++) {
        WaterLayer *layer = (water_grids + grid_index)->layers;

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
            uvs[i * 2] = 0.5f;
            uvs[i * 2 + 1] = 0.5f;
        } else if (layer->uv_mode == 2) {
            float u = (float)(i % (water_grids + grid_index)->columns) / (float)(water_grids + grid_index)->columns;
            float v = (float)(i / (water_grids + grid_index)->columns) / (float)(water_grids + grid_index)->rows;

            if (uvs != 0) {   /* as the original writes it: uvs is never 0 here */
                uvs[i * 2] = n.x + layer->uv_scale * u;
                uvs[i * 2 + 1] = n.z + layer->uv_scale * v;
            }
        }
    }
    RpGeometryUnlock(geometry);
}
