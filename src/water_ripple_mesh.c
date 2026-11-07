/* water_ripple_mesh 0x1e2778: rewrites the texture coordinates of a water grid's model: uv mode 1 gives every point (0.5, 0.5), mode 2 the grid normal's (x, z) plus the layer's scale times the point's (column / columns, row / rows). */
#include "water.h"
#include "model.h"

/* Geometry fields the code reads (verified): atomic +0x18 geometry; geometry +0x34 texture coordinates, +0x68 morph targets; morph target +0x14 vertices. */
typedef struct MorphTarget { char unknown_00[0x14]; RwV3d *vertices; } MorphTarget;
typedef struct WaterGeometry {
    char unknown_00[0x34];
    float *uvs;                  /* +0x34 */
    char unknown_38[0x30];
    MorphTarget *morph;          /* +0x68 */
} WaterGeometry;
typedef struct WaterAtomic { char unknown_00[0x18]; WaterGeometry *geometry; } WaterAtomic;

void water_ripple_mesh(int grid_index, void *model)
{
    RwV3d n;
    WaterGrid *grid;
    WaterAtomic *atomic;
    WaterGeometry *geometry;
    float *uv;
    int i;

    if ((unsigned int)(grid_index - 1) >= WATER_GRID_SLOTS)
        return;
    grid = &water_grids[grid_index - 1];
    if (grid->used == 0)
        return;
    n = grid->normal;
    {   /* the unit normal, by vrsqrt on VU0 (verified) */
        float t[4] __attribute__((aligned(16)));
        t[0] = n.x; t[1] = n.y; t[2] = n.z;
        __asm__ __volatile__(
            "lqc2 $vf5, %0\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vrsqrt Q, $vf0w, $vf4x\n\t"
            "vwaitq\n\t"
            "vmulq.xyz $vf5, $vf5, Q\n\t"
            "vnop\n\t"
            "sqc2 $vf5, %0"
            : "+m"(t));
        n.x = t[0]; n.y = t[1]; n.z = t[2];
    }
    atomic = model_first_atomic(model);
    geometry = atomic->geometry;
    uv = geometry->uvs;
    if (uv == 0)
        return;
    RpGeometryLock(geometry, 0x16);
    for (i = 0; i < grid->vertex_count; i++) {
        WaterLayer *layer = grid->layers;

        if (layer->uv_mode == 1) {
            /* The original also computes the view ray reflected in the normal here and
             * discards it (it only writes dead stack; inferred), so it is left out. */
            uv[0] = 0.5f;
            uv[1] = 0.5f;
        } else if (layer->uv_mode == 2) {
            float u = (float)(i % grid->columns) / (float)grid->columns;
            float v = (float)(i / grid->columns) / (float)grid->rows;

            uv[0] = n.x + layer->uv_scale * u;
            uv[1] = n.z + layer->uv_scale * v;
        }
        uv += 2;
    }
    RpGeometryUnlock(geometry);
}
