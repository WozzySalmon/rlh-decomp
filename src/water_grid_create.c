/* water_grid_create 0x1e32d0: UNCHECKED (match_check.py: NO MATCH, 685 words differ, ours 838 words, original 838;
 * the slot walk multiplies slot by 192 where the original walks a grid pointer, the assignment block makes copies
 * of the grid base where the original builds three corner bases, and the layer and point loops rebuild
 * water_grids[slot] with the constant added the other way round and differ in register choice and instruction
 * order).
 * The frame is the original's 336 bytes, with six float saves; the colour and corner temporaries live in v[].
 * Makes a water ripple grid in the first free slot of water_grids (verified: disassembly; names inferred) and returns its 1-based
 * number, 0 when no slot is free, the first corner edge is shorter than 1e-3 or an allocation fails (the grid is freed again).
 * The columns and rows are clamped to 2..64. Shape 1 is a cylinder (a is the centre, b.x the radius, b.y the height, the points
 * go round it); any other shape is a parallelogram from corner a with edges b - a and c - a, whose unit normal and offset d are
 * stored (a plane with a mostly vertical normal, |y| > 0.95, becomes shape 2). It allocates the points (16 bytes each), the layer
 * records (28 bytes) with their texture coordinates, and the height, velocity and acceleration arrays; lays the points out
 * with their texture coordinates and the triangle indices; builds the model from them and gives it to the owner actor. */
#include "water.h"
#include "bitmap.h"
#include "maths.h"
#include "mem.h"
#include "model.h"
#include "system.h"
#include "actor_create.h"

/* A layer's colour word: copied four bytes at a time (byte alignment). */
typedef struct WaterColour { unsigned char c[4]; } WaterColour;

OWN(0x410928, WaterColour water_default_colour);   /* the colour of a layer given none (verified use; value open) */

/* Pins in the body, so that the allocator hands out the original's registers (nothing else gave them; they write no
 * instruction): the slot in s6, a point-loop local in s5, the layer counter in s2, the grid pointer in s0, the
 * columns in s4 and the index count in s3; the pointer a reaches s7 through the entry copy, which the original also
 * makes in its prologue. With those registers busy, the address base lands in s8. The declarations' order sets
 * which stack slot each local gets: total, nrows, indices, rows_less_one and result land where the original has
 * them (indices at 108, rows_less_one at 112, result at 116). */
int water_grid_create(float amplitude_limit, float coupling, float damping, float velocity_gain, int shape, RwV3d *a, RwV3d *b, RwV3d *c,
                      int columns, int rows, int layer_count, int *uv_modes, int *layer_word_4, int *textures, unsigned char *colours,
                      float *uv_scales, Actor *owner)
{
    register int slot asm("$22");
    register int cols asm("$20");
    int total;
    int nrows;
    short *indices;
    int rows_less_one;
    int result;
    register int i asm("$18");
    int j;
    register int k asm("$21");
    int index;
    register int index_count asm("$19");
    short *out;
    register WaterGrid *g asm("$16");
    RwV3d d1;
    RwV3d d2;
    RwV3d n;
    float v[4] __attribute__((aligned(16)));
    float offset;
    RwV3d *pos;
    void *clump;

    slot = 0;
    if (water_grids[0].used) {
        slot = 1;
        while (slot < WATER_GRID_SLOTS && water_grids[slot].used)
            slot++;
    }
    if (slot == WATER_GRID_SLOTS)
        return 0;
    cols = columns < 2 ? 2 : (columns > 64 ? 64 : columns);
    nrows = rows < 2 ? 2 : (rows > 64 ? 64 : rows);
    if (layer_count == 0)
        return 0;
    d1.x = b->x - a->x;
    d1.y = b->y - a->y;
    d1.z = b->z - a->z;
    d2.x = c->x - a->x;
    d2.y = c->y - a->y;
    d2.z = c->z - a->z;
    if (shape != 1) {
        n.x = d1.y * d2.z - d2.y * d1.z;
        n.y = d1.z * d2.x - d2.z * d1.x;
        n.z = d1.x * d2.y - d2.x * d1.y;
        v[0] = n.x;
        v[1] = n.y;
        v[2] = n.z;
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
            : "=m"(*(Vec4f *)v) : "0"(*(Vec4f *)v));
        n.x = v[0];
        n.y = v[1];
        n.z = v[2];
        pos = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
        v[0] = a->x + pos->x;
        v[1] = a->y + pos->y;
        v[2] = a->z + pos->z;
        offset = -(v[0] * n.x + v[1] * n.y + v[2] * n.z);
        if (d1.x * d1.x + d1.y * d1.y + d1.z * d1.z < 1e-6)
            return 0;
        if (__builtin_fabsf(n.y) > 0.95f)
            shape = 2;
    }
    memset(&water_grids[slot], 0, sizeof(WaterGrid));
    total = cols * nrows;
    if (shape == 1) {
        rows_less_one = nrows - 1;
        index_count = rows_less_one * cols * 6;
    } else {
        rows_less_one = nrows - 1;
        index_count = rows_less_one * (cols - 1) * 6;
    }
    g = &water_grids[slot];
    g->vertex_count = total;
    mem_layer_push(9, 0);
    g->positions = mem_alloc_tracked(total * 16);
    mem_layer_pop(9);
    if (g->positions == 0)
        goto fail;
    memset(g->positions, 0, total * 16);
    g->shape = shape;
    g->layer_count = layer_count;
    mem_layer_push(9, 0);
    g->layers = mem_alloc_tracked(layer_count * 28);
    mem_layer_pop(9);
    if (g->layers == 0)
        goto fail;
    memset(g->layers, 0, layer_count * 28);
    mem_layer_push(9, 0);
    g->velocity = mem_alloc_tracked(total * 4);
    mem_layer_pop(9);
    if (g->velocity == 0)
        goto fail;
    memset(g->velocity, 0, total * 4);
    mem_layer_push(9, 0);
    g->accel = mem_alloc_tracked(total * 4);
    mem_layer_pop(9);
    if (g->accel == 0)
        goto fail;
    memset(g->accel, 0, total * 4);
    mem_layer_push(9, 0);
    g->heights = mem_alloc_tracked(total * 4);
    mem_layer_pop(9);
    if (g->heights == 0) {
fail:
        water_grid_free(slot + 1);
        return 0;
    }
    memset(g->heights, 0, total * 4);
    indices = mem_alloc_tracked(index_count * 2);
    water_grids[slot].amplitude_limit = amplitude_limit;
    water_grids[slot].corner_a.x = a->x;
    water_grids[slot].columns = cols;
    water_grids[slot].used = 1;
    water_grids[slot].corner_a.y = a->y;
    water_grids[slot].rows = nrows;
    water_grids[slot].corner_a.z = a->z;
    water_grids[slot].corner_b.x = b->x;
    water_grids[slot].corner_b.y = b->y;
    water_grids[slot].corner_b.z = b->z;
    water_grids[slot].corner_c.x = c->x;
    water_grids[slot].corner_c.y = c->y;
    water_grids[slot].corner_c.z = c->z;
    result = slot + 1;
    for (i = 0; i < layer_count; i++) {
        mem_layer_push(9, 0);
        water_grids[slot].layers[i].uvs = mem_alloc_tracked(total * 8);
        mem_layer_pop(9);
        if (water_grids[slot].layers[i].uvs == 0) {
            water_grid_free(result);
            return 0;
        }
        memset(water_grids[slot].layers[i].uvs, 0, total * 8);
        for (k = 0; k < total * 2; k++)
            water_grids[slot].layers[i].uvs[k] = 0.5f;
        if (uv_modes == 0)
            water_grids[slot].layers[i].uv_mode = 0;
        else
            water_grids[slot].layers[i].uv_mode = uv_modes[i];
        if (colours == 0)
            *(WaterColour *)water_grids[slot].layers[i].colour = water_default_colour;
        else
            *(WaterColour *)water_grids[slot].layers[i].colour = ((WaterColour *)colours)[i];
        if (uv_scales == 0)
            water_grids[slot].layers[i].uv_scale = 1.0f;
        else
            water_grids[slot].layers[i].uv_scale = uv_scales[i];
        if (layer_word_4 == 0)
            *(int *)((char *)&water_grids[slot].layers[i] + 4) = 0;
        else
            *(int *)((char *)&water_grids[slot].layers[i] + 4) = layer_word_4[i];
        if (textures[i] > 0) {
            water_grids[slot].layers[i].texture = bitmap_slots[textures[i]];
            if (bitmap_slots[textures[i]] == 0)
                water_grids[slot].layers[i].raster = 0;
            else
                water_grids[slot].layers[i].raster = *(int *)bitmap_slots[textures[i]];
        } else {
            water_grids[slot].layers[i].texture = 0;
            water_grids[slot].layers[i].raster = 0;
        }
    }
    if (shape != 1) {
        water_grids[slot].normal.x = n.x;
        water_grids[slot].normal.y = n.y;
        water_grids[slot].normal.z = n.z;
        water_grids[slot].offset = offset;
    } else {
        water_grids[slot].normal.x = a->x;
        water_grids[slot].normal.y = a->y;
        water_grids[slot].normal.z = a->z;
        water_grids[slot].offset = b->x;
    }
    ((float *)water_grids[slot].unknown_10)[0] = 0.0f;
    ((float *)water_grids[slot].unknown_10)[2] = 0.0f;
    ((float *)water_grids[slot].unknown_10)[1] = 0.0f;
    index = 0;
    index_count = 0;
    out = indices;
    for (j = 0; j < nrows; j++) {
        float fv = (float)j / (float)rows_less_one;

        for (i = 0; i < cols; i++) {
            float fu = (float)i / (float)(cols - 1);
            float x;
            float y;
            float z;
            float fu2;

            if (shape == 1) {
                int t;

                if (fu < 0.5f)
                    fu2 = fu + fu;
                else
                    fu2 = (1.0f - fu) + (1.0f - fu);
                y = a->y + b->y * fv;
                t = (int)((((float)i * 6.2831855f) / (float)cols) * 2048.0f / 6.2831855f) & 0x7ff;
                x = a->x + b->x * cos_table[t];
                z = a->z + b->x * sin_table[t];
            } else {
                fu2 = fu;
                x = a->x + fu * d1.x + fv * d2.x;
                y = a->y + fu * d1.y + fv * d2.y;
                z = a->z + fu * d1.z + fv * d2.z;
            }
            water_grids[slot].positions[index * 4 + 2] = z;
            water_grids[slot].positions[index * 4] = x;
            water_grids[slot].positions[index * 4 + 1] = y;
            for (k = 0; k < layer_count; k++) {
                water_grids[slot].layers[k].uvs[index * 2] = fu2 * uv_scales[k];
                water_grids[slot].layers[k].uvs[index * 2 + 1] = fv * uv_scales[k];
            }
            if (j < rows_less_one) {
                if (i < cols - 1) {
                    index_count += 6;
                    *out++ = index + cols + 1;
                    *out++ = index + 1;
                    *out++ = index;
                    *out++ = index;
                    *out++ = index + cols;
                    *out++ = index + cols + 1;
                } else if (shape == 1) {
                    *out++ = index + 1;
                    index_count += 6;
                    *out++ = index - cols + 1;
                    *out++ = index;
                    *out++ = index;
                    *out++ = index + cols;
                    *out++ = index + 1;
                }
            }
            index++;
        }
    }
    g = &water_grids[slot];
    g->at_rest = 1;
    g->vertex_count = index;
    g->coupling = coupling;
    g->damping = damping;
    g->velocity_gain = velocity_gain;
    g->triangles = index_count / 3;
    mem_layer_push(9, 0);
    *(WaterColour *)v = *(WaterColour *)colours;   /* the colour word, in v, dead since the normal (the original copies it there too) */
    clump = model_create_mesh_clump(g->vertex_count, g->positions, g->triangles, indices, g->layers[0].uvs, *textures,
                                    *(unsigned int *)v, 1, 0);
    mem_layer_pop(9);
    actor_build_model_instance(owner, clump);
    g->owner = owner;
    if (indices)
        mem_free_tracked(indices);
    return result;
}
