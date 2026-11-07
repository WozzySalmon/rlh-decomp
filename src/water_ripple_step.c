/* water_ripple_step 0x1e46d0: one step of a water grid's ripple simulation. Each point pulls its eight neighbours (four straight, four at 1/sqrt 2 of the coupling; a cylinder grid wraps its columns) towards its height into an acceleration buffer; velocity += 0.02 acceleration, height += velocity + gain acceleration, then the model's vertices are moved along the normal (a cylinder: scaled about its centre) and heights damped. Tracks the amplitude and marks the grid at rest when every height is under 5e-5. Rebuilds the surface when asked, or when it has just come to rest (verified). */
#include "water.h"
#include "water_mesh.h"

/* The model record reaches its geometry through a pointer at +8, 0x28 before which the geometry pointer sits (verified). */
typedef struct WaterModel { char unknown_00[0x08]; char *inner; } WaterModel;

/* The length of the first three floats of the game camera, by vsqrt on VU0 (verified). */
static float vu0_length3(void *p)
{
    float t[4] __attribute__((aligned(16)));
    float r;

    t[0] = ((float *)p)[0]; t[1] = ((float *)p)[1]; t[2] = ((float *)p)[2];
    __asm__ __volatile__(
        "lqc2 $vf5, %2\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r), "+m"(t) : : "$8");
    return r;
}

static float fabs_(float x) { return x < 0.0f ? -x : x; }

void water_ripple_step(int grid_index, void *model, int unused, int force_rebuild)
{
    WaterGrid *grid;
    WaterMeshGeometry *geometry;
    RwV3d *out;
    float *h;
    float k, k2, keep;
    int quiet;
    int count;
    int rows, cols;
    int idx;
    int r, c;
    int settled_now = 0;

    if ((unsigned int)(grid_index - 1) >= WATER_GRID_SLOTS)
        return;
    grid = &water_grids[grid_index - 1];
    if (grid->used == 0)
        return;
    if (grid->mesh_ready == 0) {
        if (vu0_length3(&game_camera) != 0.0f) {
            water_ripple_mesh(grid_index, model);
            grid->mesh_ready = 1;
            goto run;
        }
    }
    if (grid->at_rest != 0)
        return;
run:
    k = grid->coupling;
    keep = 1.0f - grid->damping;
    k2 = k * 0.70710677f;
    h = grid->heights;
    count = grid->vertex_count;
    quiet = 0;
    if (count > 0 && fabs_(h[0]) < 5e-5f) {
        quiet = 1;
        while (quiet < count && fabs_(h[quiet]) < 5e-5f)
            quiet++;
    }
    if (quiet == grid->vertex_count) {
        grid->at_rest = 1;
        memset(h, 0, quiet * 4);
        settled_now = 1;
        memset(grid->velocity, 0, quiet * 4);
        if (force_rebuild != 0)
            settled_now = 0;
    }
    geometry = *(WaterMeshGeometry **)(((WaterModel *)model)->inner - 0x28);
    out = (RwV3d *)geometry->morph->vertices;
    RpGeometryLock(geometry, 0x16);
    memset(grid->accel, 0, grid->vertex_count * 4);

    cols = grid->columns;
    idx = cols;
    {
        float *acc = grid->accel;
        int cyl;
        float f;

        for (r = 1; r < grid->rows - 1; r++) {
            cyl = grid->shape == 1;
            cols = grid->columns;
            if (cyl) {   /* column 0: its west neighbour is the row's last point */
                f = (h[idx] - h[idx - cols]) * k;  acc[idx] -= f;  acc[idx - cols] += f;
                f = (h[idx] - h[idx + cols - 1]) * k;  acc[idx] -= f;  acc[idx + cols - 1] += f;
                f = (h[idx] - h[idx + cols]) * k;  acc[idx] -= f;  acc[idx + cols] += f;
                f = (h[idx] - h[idx + 1]) * k;  acc[idx + 1] += f;  acc[idx] -= f;
                f = (h[idx] - h[idx - 1]) * k2;  acc[idx] -= f;  acc[idx - 1] += f;
                f = (h[idx] - h[idx + 2 * cols - 1]) * k2;  acc[idx] -= f;  acc[idx + 2 * cols - 1] += f;
                f = (h[idx] - h[idx - cols + 1]) * k2;  acc[idx] -= f;  acc[idx - cols + 1] += f;
                f = (h[idx] - h[idx + cols + 1]) * k2;  acc[idx] -= f;  acc[idx + cols + 1] += f;
            }
            idx++;
            if (1 < cols - 1) {
                c = 1;
                do {
                    c++;
                    cols = grid->columns;
                    f = (h[idx] - h[idx - cols]) * k;  acc[idx] -= f;  acc[idx - cols] += f;
                    f = (h[idx] - h[idx - 1]) * k;  acc[idx - 1] += f;  acc[idx] -= f;
                    f = (h[idx] - h[idx + cols]) * k;  acc[idx] -= f;  acc[idx + cols] += f;
                    f = (h[idx] - h[idx + 1]) * k;  acc[idx + 1] += f;  acc[idx] -= f;
                    f = (h[idx] - h[idx - cols - 1]) * k2;  acc[idx] -= f;  acc[idx - cols - 1] += f;
                    f = (h[idx] - h[idx + cols - 1]) * k2;  acc[idx] -= f;  acc[idx + cols - 1] += f;
                    f = (h[idx] - h[idx - cols + 1]) * k2;  acc[idx] -= f;  acc[idx - cols + 1] += f;
                    f = (h[idx] - h[idx + cols + 1]) * k2;  acc[idx] -= f;  acc[idx + cols + 1] += f;
                    idx++;
                } while (c < cols - 1);
            }
            if (grid->shape == 1) {   /* last column: its east neighbour is the row's first point */
                cols = grid->columns;
                f = (h[idx] - h[idx - cols]) * k;  acc[idx] -= f;  acc[idx - cols] += f;
                f = (h[idx] - h[idx - 1]) * k;  acc[idx - 1] += f;  acc[idx] -= f;
                f = (h[idx] - h[idx + cols]) * k;  acc[idx] -= f;  acc[idx + cols] += f;
                f = (h[idx] - h[idx - cols + 1]) * k;  acc[idx - cols + 1] += f;  acc[idx] -= f;
                f = (h[idx] - h[idx - cols - 1]) * k2;  acc[idx] -= f;  acc[idx - cols - 1] += f;
                f = (h[idx] - h[idx + cols - 1]) * k2;  acc[idx] -= f;  acc[idx + cols - 1] += f;
                f = (h[idx] - h[idx - 2 * cols + 1]) * k2;  acc[idx] -= f;  acc[idx - 2 * cols + 1] += f;
                f = (h[idx] - h[idx + 1]) * k2;  acc[idx] -= f;  acc[idx + 1] += f;
            }
            idx++;
        }
    }

    rows = grid->vertex_count;
    grid->amplitude = 0.0f;
    for (idx = 0; idx < rows; idx++) {
        float limit = grid->amplitude_limit;
        float v, clamped;
        RwV3d *p;

        v = grid->velocity[idx] + grid->accel[idx] * 0.02f;
        grid->velocity[idx] = v;
        h[idx] = h[idx] + (v + grid->velocity_gain * grid->accel[idx]);
        if ((double)limit > 1e-6) {
            clamped = h[idx];
            if (clamped < limit) {
                if (!(-limit < clamped))
                    clamped = -limit;
            } else {
                clamped = limit;
            }
        } else {
            clamped = h[idx];
        }
        if (grid->amplitude < clamped)
            grid->amplitude = clamped;
        p = (RwV3d *)((char *)grid->positions + idx * 16);
        if (grid->shape == 1) {
            float s = (clamped + grid->offset) / grid->offset;

            out[idx].x = grid->normal.x + (p->x - grid->normal.x) * s;
            out[idx].y = p->y;
            out[idx].z = grid->normal.z + (p->z - grid->normal.z) * s;
        } else {
            out[idx].x = p->x + grid->normal.x * clamped;
            out[idx].y = p->y + grid->normal.y * clamped;
            out[idx].z = p->z + grid->normal.z * clamped;
        }
        h[idx] = h[idx] * keep;
    }
    if ((double)grid->amplitude_limit > 1e-6)
        grid->amplitude = grid->amplitude / grid->amplitude_limit;
    if (grid->amplitude > 1.0f)
        grid->amplitude = 1.0f;
    if (force_rebuild != 0 || settled_now)
        water_surface_rebuild(grid_index, model);
    RpGeometryUnlock(geometry);
}
