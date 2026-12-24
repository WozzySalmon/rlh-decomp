/* water_grid_create 0x1e32d0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since its index loop
 * is indices[n++], its first line's y is the point loop's y, each loop has its own counter, and the colour is a
 * local of its own block).
 * Makes a water ripple grid in the first free slot of water_grids (verified: disassembly;
 * names inferred) and returns its 1-based number, 0 when no slot is free, there are no layers, the first corner edge is
 * shorter than 1e-3 or an allocation fails (the grid is freed again). The columns and rows are clamped to 2..64.
 * Shape 1 is a cylinder (a is the centre, b.x the radius, b.y the height, the points go round it); any other shape is
 * a parallelogram from corner a with edges b - a and c - a, whose unit normal and offset d are stored (a plane with a
 * mostly vertical normal, |y| > 0.95, becomes shape 2). It allocates the points (16 bytes each), the layer records (28
 * bytes) with their texture coordinates, and the height, velocity and acceleration arrays; lays the points out with
 * their texture coordinates and the triangle indices; builds the model from them and gives it to the owner actor. */
#include "water.h"
#include "bitmap.h"
#include "maths.h"
#include "mem.h"
#include "model.h"
#include "system.h"
#include "actor_create.h"

/* A layer's colour word: copied four bytes at a time (byte alignment). */
typedef struct WaterColour { unsigned char c[4]; } WaterColour;

/* One point of the grid's mesh (16 bytes; the fourth word is not written here). */
typedef struct WaterPoint { float x, y, z, w; } WaterPoint;

OWN(0x410928, WaterColour water_default_colour);   /* the colour of a layer given none (verified use; value open) */

/* The grid being made, and its layer i. The original works both out again at each use. */
#define GRID (water_grids + slot)
#define LAYER (GRID->layers + i)

static __inline__ void vector_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ int clamp_side(int v)
{
    if (v < 2)
        return 2;
    return v > 64 ? 64 : v;
}

/* The offset d of the plane through corner a (relative to the owner) with unit normal n. */
static __inline__ float plane_offset(RwV3d *a, Actor *owner, RwV3d *n)
{
    RwV3d at __attribute__((aligned(16)));
    RwV3d *p = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    float x = a->x + p->x;
    float y = a->y + p->y;
    float z = a->z + p->z;

    at.x = x;
    at.y = y;
    at.z = z;
    return -(at.x * n->x + at.y * n->y + at.z * n->z);
}

int water_grid_create(int shape, RwV3d *a, RwV3d *b, RwV3d *c, int columns, int rows,
                      float amplitude_limit, float coupling, float damping, float velocity_gain,
                      int layer_count, int *uv_modes, int *draw_modes, int *textures, unsigned char *colours,
                      float *uv_scales, Actor *owner)
{
    int cols;
    int i;
    int j;
    int nrows;
    int used;      /* the indices written so far; first how many there will be */
    int slot;
    int total;     /* the points; then the running point */
    int k;
    int m;
    short *indices;
    RwV3d d1;
    RwV3d d2;
    RwV3d n;
    float offset;
    float y = a->y;
    void *clump;

    for (slot = 0; slot < WATER_GRID_SLOTS && water_grids[slot].used; slot++)
        ;
    if (slot == WATER_GRID_SLOTS)
        return 0;
    cols = clamp_side(columns);
    nrows = clamp_side(rows);
    if (layer_count == 0)
        return 0;
    d1.x = b->x - a->x;
    d1.y = b->y - y;
    d1.z = b->z - a->z;
    d2.x = c->x - a->x;
    d2.y = c->y - a->y;
    d2.z = c->z - a->z;
    if (shape != 1) {
        n.x = d1.y * d2.z - d2.y * d1.z;
        n.y = d1.z * d2.x - d2.z * d1.x;
        n.z = d1.x * d2.y - d2.x * d1.y;
        vec3_normalize_inline(&n);
        offset = plane_offset(a, owner, &n);
        if (d1.x * d1.x + d1.y * d1.y + d1.z * d1.z < 1e-6)
            return 0;
        if (__builtin_fabsf(n.y) > 0.95f)
            shape = 2;
    }
    memset(GRID, 0, sizeof(WaterGrid));
    total = cols * nrows;
    used = shape != 1 ? (nrows - 1) * (cols - 1) * 6 : (nrows - 1) * cols * 6;
    GRID->vertex_count = total;

    mem_layer_push(9, 0);
    GRID->positions = mem_alloc_tracked(total * 16);
    mem_layer_pop(9);
    if (GRID->positions == 0) {
        water_grid_free(slot + 1);
        return 0;
    }
    memset(GRID->positions, 0, total * 16);
    GRID->shape = shape;
    GRID->layer_count = layer_count;
    mem_layer_push(9, 0);
    GRID->layers = mem_alloc_tracked(layer_count * 28);
    mem_layer_pop(9);
    if (GRID->layers == 0) {
        water_grid_free(slot + 1);
        return 0;
    }
    memset(GRID->layers, 0, layer_count * 28);
    mem_layer_push(9, 0);
    GRID->velocity = mem_alloc_tracked(total * 4);
    mem_layer_pop(9);
    if (GRID->velocity == 0) {
        water_grid_free(slot + 1);
        return 0;
    }
    memset(GRID->velocity, 0, total * 4);
    mem_layer_push(9, 0);
    GRID->accel = mem_alloc_tracked(total * 4);
    mem_layer_pop(9);
    if (GRID->accel == 0) {
        water_grid_free(slot + 1);
        return 0;
    }
    memset(GRID->accel, 0, total * 4);
    mem_layer_push(9, 0);
    GRID->heights = mem_alloc_tracked(total * 4);
    mem_layer_pop(9);
    if (GRID->heights == 0) {
        water_grid_free(slot + 1);
        return 0;
    }
    memset(GRID->heights, 0, total * 4);
    indices = mem_alloc_tracked(used * 2);
    GRID->used = 1;
    GRID->amplitude_limit = amplitude_limit;
    GRID->rows = nrows;
    GRID->columns = cols;
    vector_copy(&GRID->corner_a, a);
    vector_copy(&GRID->corner_b, b);
    vector_copy(&GRID->corner_c, c);

    for (i = 0; i < layer_count; i++) {
        mem_layer_push(9, 0);
        LAYER->uvs = mem_alloc_tracked(total * 8);
        mem_layer_pop(9);
        if (LAYER->uvs == 0) {
            water_grid_free(slot + 1);
            return 0;
        }
        memset(LAYER->uvs, 0, total * 8);
        for (m = 0; m < total * 2; m++)
            LAYER->uvs[m] = 0.5f;
        if (uv_modes)
            LAYER->uv_mode = uv_modes[i];
        else
            LAYER->uv_mode = 0;
        if (colours)
            *(WaterColour *)LAYER->colour = ((WaterColour *)colours)[i];
        else
            *(WaterColour *)LAYER->colour = water_default_colour;
        if (uv_scales)
            LAYER->uv_scale = uv_scales[i];
        else
            LAYER->uv_scale = 1.0f;
        if (draw_modes)
            LAYER->draw_mode = draw_modes[i];
        else
            LAYER->draw_mode = 0;
        if (textures[i] > 0) {
            LAYER->texture = bitmap_slots[textures[i]];
            if (LAYER->texture)
                LAYER->raster = *(int *)LAYER->texture;
            else
                LAYER->raster = 0;
        } else {
            LAYER->raster = 0;
            LAYER->texture = 0;
        }
    }

    if (shape != 1) {
        vector_copy(&GRID->normal, &n);
        GRID->offset = offset;
    } else {
        vector_copy(&GRID->normal, a);
        GRID->offset = b->x;
    }
    {
        RwV3d *o = &GRID->unknown_10;

        o->x = o->y = o->z = 0.0f;
    }

    total = 0;
    used = 0;
    for (j = 0; j < nrows; j++) {
        float fv = (float)j / (float)(nrows - 1);

        for (k = 0; k < cols; k++) {
            float fu = (float)k / (float)(cols - 1);
            float x;
            float z;
            float u;

            if (shape != 1) {
                x = a->x + fu * d1.x + fv * d2.x;
                y = a->y + fu * d1.y + fv * d2.y;
                z = a->z + fu * d1.z + fv * d2.z;
                u = fu;
            } else {
                float angle = (float)k * 6.2831855f / (float)cols;
                int t;

                if (fu < 0.5f)
                    u = fu * 2.0f;
                else
                    u = (1.0f - fu) * 2.0f;
                t = (int)(angle * 2048.0f / 6.2831855f) & 0x7ff;
                x = a->x + b->x * cos_table[t];
                y = a->y + b->y * fv;
                z = a->z + b->x * sin_table[t];
            }
            ((WaterPoint *)GRID->positions)[total].x = x;
            ((WaterPoint *)GRID->positions)[total].y = y;
            ((WaterPoint *)GRID->positions)[total].z = z;
            for (i = 0; i < layer_count; i++) {
                ((RwV2d *)LAYER->uvs)[total].x = u * uv_scales[i];
                ((RwV2d *)LAYER->uvs)[total].y = fv * uv_scales[i];
            }
            if (j < nrows - 1) {
                if (k < cols - 1) {
                    indices[used++] = total + cols + 1;
                    indices[used++] = total + 1;
                    indices[used++] = total;
                    indices[used++] = total;
                    indices[used++] = total + cols;
                    indices[used++] = total + cols + 1;
                } else if (shape == 1) {      /* the last column joins the first */
                    indices[used++] = total + 1;
                    indices[used++] = total - cols + 1;
                    indices[used++] = total;
                    indices[used++] = total;
                    indices[used++] = total + cols;
                    indices[used++] = total + 1;
                }
            }
            total++;
        }
    }
    GRID->at_rest = 1;
    GRID->vertex_count = total;
    GRID->triangles = used / 3;
    GRID->coupling = coupling;
    GRID->damping = damping;
    GRID->velocity_gain = velocity_gain;

    mem_layer_push(9, 0);
    {
        MeshColour colour = *(MeshColour *)colours;

        clump = model_create_mesh_clump(GRID->vertex_count, GRID->positions, GRID->triangles, indices,
                                        GRID->layers->uvs, *textures, colour, 1, 0);
    }
    mem_layer_pop(9);
    actor_build_model_instance(owner, clump);
    GRID->owner = owner;
    if (indices)
        mem_free_tracked(indices);
    return slot + 1;
}
