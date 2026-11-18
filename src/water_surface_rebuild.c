/* water_surface_rebuild 0x1e2a70: rebuilds a water grid model's vertex normals and texture coordinates from the
 * ripple heights. Each triangle adds a face normal to its three vertices (from the heights for a cylinder grid or
 * a type 0x60 water, else from the vertex positions, flipped to face the grid normal); each normal is then
 * normalised and, if the model has texture coordinates, uv mode 1 sets (0.5 x + 0.5, 0.5 y + 0.5) and mode 2 sets
 * (x + scale column / columns, z + scale row / rows) (verified; the camera-relative vector the original works out
 * first is never used, so only its callee is kept). */
#include "water.h"
#include "water_mesh.h"
#include "model.h"

/* Normalises on VU0 as the original does: x, y, z through vrsqrt (verified). */
static void normalise_vu0(float *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v[0]; t[1] = v[1]; t[2] = v[2];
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
        : "=m"(*(Vec4f *)t) : "0"(*(Vec4f *)t));
    v[0] = t[0]; v[1] = t[1]; v[2] = t[2];
}

static void add_to(RwV3d *n, float x, float y, float z)
{
    n->x = n->x + x;
    n->y = n->y + y;
    n->z = n->z + z;
}

void water_surface_rebuild(int grid_index, void *model)
{
    WaterGrid *grid;
    WaterMeshAtomic *atomic;
    WaterMeshGeometry *geometry;
    RwV3d *vertices;
    RwV3d *normals;
    float *uvs;
    unsigned short *tri;
    RwV3d *eye;
    int i;
    int count;

    if ((unsigned int)(grid_index - 1) >= WATER_GRID_SLOTS)
        return;
    grid = &water_grids[grid_index - 1];
    if (grid->used == 0)
        return;
    /* The original works out the water's position relative to the grid and never reads it (inferred). */
    eye = grid->owner->attach ? actor_target_position(grid->owner->attach) : 0;
    (void)eye;

    atomic = model_first_atomic(model);
    geometry = atomic->geometry;
    uvs = geometry->uvs;
    normals = geometry->morph->normals;
    vertices = geometry->morph->vertices;
    tri = geometry->triangles;
    memset(normals, 0, grid->vertex_count * 12);

    if (grid->shape == 1 || WATER_DATA(grid->owner)->type == 0x60) {
        for (i = grid->triangles; i > 0; i--) {
            int i0 = tri[0], i1 = tri[1], i2 = tri[2];
            int d01 = i1 - i0, d02 = i2 - i0;
            float a1 = (d01 == 1 || grid->columns < d01) ? 0.05f : 0.0f;
            float b1 = (d01 < 2) ? 0.0f : 0.05f;
            float dh1 = grid->heights[i1] - grid->heights[i0];
            float a2 = (d02 == 1 || grid->columns < d02) ? 0.05f : 0.0f;
            float b2 = (d02 < 2) ? 0.0f : 0.05f;
            float dh2 = grid->heights[i2] - grid->heights[i0];
            float nx = b1 * dh2 - b2 * dh1;
            float ny = dh1 * a2 - dh2 * a1;
            float nz = a1 * b2 - a2 * b1;

            tri += 4;
            add_to(&normals[i0], nx, ny, nz);
            add_to(&normals[i1], nx, ny, nz);
            add_to(&normals[i2], nx, ny, nz);
        }
    } else {
        for (i = grid->triangles; i > 0; i--) {
            RwV3d *p0 = &vertices[tri[0]];
            RwV3d *p1 = &vertices[tri[1]];
            RwV3d *p2 = &vertices[tri[2]];
            float e1x = p1->x - p0->x, e1y = p1->y - p0->y, e1z = p1->z - p0->z;
            float e2x = p2->x - p0->x, e2y = p2->y - p0->y, e2z = p2->z - p0->z;
            float nz = e1x * e2y - e2x * e1y;
            float ny = e1z * e2x - e2z * e1x;
            float nx = e1y * e2z - e2y * e1z;
            float dot = nx * grid->normal.x + ny * grid->normal.y + nz * grid->normal.z;

            if (dot < 0.0f) {
                nx = -nx; ny = -ny; nz = -nz;
            }
            add_to(&normals[tri[0]], nx, ny, nz);
            add_to(&normals[tri[1]], nx, ny, nz);
            add_to(&normals[tri[2]], nx, ny, nz);
            tri += 4;
        }
    }

    count = grid->vertex_count;
    if (count > 0) {
        int mode = grid->layers->uv_mode;
        float *uv = uvs;

        for (i = 0; i < count; i++) {
            if (mode == 1) {
                float n[3];

                n[0] = normals[i].x; n[1] = normals[i].y; n[2] = normals[i].z;
                normalise_vu0(n);
                normals[i].x = n[0]; normals[i].y = n[1]; normals[i].z = n[2];
                if (uvs) {
                    uv[0] = n[0] * 0.5f + 0.5f;
                    uv[1] = n[1] * 0.5f + 0.5f;
                }
            } else if (mode == 2) {
                float n[3];
                float fc = (float)grid->columns;
                float fr = (float)grid->rows;
                float fu = (float)(i % grid->columns) / fc;
                float fv = (float)(i / grid->columns) / fr;

                n[0] = normals[i].x; n[1] = normals[i].y; n[2] = normals[i].z;
                normalise_vu0(n);
                normals[i].x = n[0]; normals[i].y = n[1]; normals[i].z = n[2];
                if (uvs) {
                    uv[0] = normals[i].x + grid->layers->uv_scale * fu;
                    uv[1] = normals[i].z + grid->layers->uv_scale * fv;
                }
            }
            uv += 2;
        }
    }
}
