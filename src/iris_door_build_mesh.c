/* iris_door_build_mesh 0x1b4b50: UNCHECKED (match_check.py: NO MATCH, 49 words differ, ours 391 words, original
 * 391; ours keeps the ring counter in t6 and the point counter in t5, the original the reverse; the frame ring's
 * counter, its index block and the tail's copy loops then follow in other registers (the copy bound in t3 where
 * the original has t4, the index in t1 where the original has t5, faces*2 in a1 where the original has a2), and at
 * the clump call ours fills the delay slot with the textures argument (54) where the original masks the colour
 * word there).
 * Builds the iris
 * door's disc mesh: five rings of 30 vertices (ring r scaled by radius * r / 4 from the blade directions), a sixth ring
 * of 30 on a square frame of the door (radius by radius * ellipse_ratio), triangle indices between
 * neighbouring rings (900 per face), then the same vertices, texture coordinates and reversed triangles again for the
 * back face (360 vertices, 600 triangles in all), and makes a clump from them (texture 54) and builds the
 * actor's model instance from it (inferred: function-notes; the allocation sizes, constants and calls verified from
 * the words). The ring loop's blade is reached as deform + point * 16 with the fields at +0x20..+0x28, the form the
 * original's single pointer and 32/36/40 offsets show (verified from the words); the record's radius is read where it
 * is used rather than cached, in the five-ring loop (the original loads deform + 0 three times per vertex there,
 * verified) and cached once in the frame ring's block, as the original's four preheader loads show. The third argument is
 * truncated to a byte (the original's `andi` on it, verified); the header still declares it int. */
#include "iris_door.h"
#include "maths.h"
#include "mem.h"
#include "model.h"
#include "actor_create.h"
#include "system.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte colour record: the clump call copies it (lwl/lwr) and masks the argument */
typedef void *(*MeshClumpFn)(int, float *, int, short *, float *, int, Rgba, int, int);

void iris_door_build_mesh(Actor *actor, IrisDoorDeform *deform, int alpha)
{
    unsigned short *indices;
    float *vertices;
    float *uvs;
    unsigned char colour[4];
    unsigned char a = alpha;
    unsigned char *colour_bytes;
    Rgba mesh_colour;
    int ring;
    int point;
    int vertex;
    int n;
    int faces;
    int i;
    void *clump;
    float zero;
    float one;
    float quarter;
    float turn;

    indices = mem_alloc_tracked(3600);
    vertices = mem_alloc_tracked(5760);
    uvs = mem_alloc_tracked(2880);
    colour_bytes = colour;
    memset(colour_bytes, 0, 4);
    vertex = 0;
    n = 0;
    turn = 0.20943952f;
    zero = 0.0f;
    quarter = 0.25f;
    one = 1.0f;
    colour[0] = 255;
    colour[1] = 255;
    colour[2] = 255;
    colour[3] = a;
    for (ring = 0; ring < 5; ring++) {
        float scale = deform->radius * (zero + one * ((float)ring * quarter));
        register IrisDoorDeform *at asm("$9"); /* nudge: the original walks the blades in t1 */
        at = deform;

        for (point = 0; point < 30; point++) {
            float *v = (float *)(vertex * 16 + (int)vertices); /* nudge: the original's addu is index first */
            float *t = (float *)(vertex * 8 + (int)uvs);

            v[0] = scale * at->blades[0].x;
            v[1] = scale * at->blades[0].y;
            v[2] = scale * at->blades[0].z;
            t[0] = v[2] / (deform->radius + deform->radius) + 0.5f;
            t[1] = v[1] / (deform->radius + deform->radius) + 0.5f;
            if (ring > 0) {
                int next;
                int next_prev;

                if (point < 29) {
                    next = vertex + 1;
                    next_prev = vertex - 29;
                } else {
                    next = ring * 30;
                    next_prev = (ring - 1) * 30;
                }
                indices[n++] = vertex - 30;
                indices[n++] = next;
                indices[n++] = vertex;
                indices[n++] = next;
                indices[n++] = vertex - 30;
                indices[n++] = next_prev;
            }
            vertex++;
            at = (IrisDoorDeform *)((char *)at + 16);
        }
    }
    {
        float radius = deform->radius;
        float half_y = radius * deform->ellipse_ratio;
        float diameter = radius + radius;
        float height = half_y + half_y;
        float *v;
        float *t;
        register int region asm("$10"); /* nudge: the original keeps the sector in t2 */
        region = 0;

        for (i = 0; i < 30; i++) {
            float angle = i * turn;
            int step = (int)(angle * 2048.0f / 6.2831855f);
            float y;
            float z;

            /* The first point of each new sector goes on the square's corner, the rest on the sine or cosine
             * (verified: the original keeps the last sector in t2 and tests it in each arm, +0x28c..+0x3a4).
             * The thresholds are 7 and 5 quarter turns (0x40afede0 at +0x26c, 0x407b53d2 at +0x31c; verified). */
            if (angle < 0.7853982f || angle > 7.0f * 0.7853982f) {
                if (region == 0) {
                    y = half_y * sin_table[step & TURN_MASK];
                    z = radius;
                } else {
                    y = -half_y;
                    z = radius;
                }
                region = 0;
            } else if (angle < 3.0f * 0.7853982f) {
                if (region == 1) {
                    y = half_y;
                    z = radius * cos_table[step & TURN_MASK];
                } else {
                    z = radius;
                    y = half_y;
                }
                region = 1;
            } else if (angle < 5.0f * 0.7853982f) {
                if (region == 2) {
                    y = half_y * sin_table[step & TURN_MASK];
                    z = -radius;
                } else {
                    y = half_y;
                    z = -radius;
                }
                region = 2;
            } else {
                if (region == 3) {
                    y = -half_y;
                    z = radius * cos_table[step & TURN_MASK];
                } else {
                    z = -radius;
                    y = -half_y;
                }
                region = 3;
            }
            v = (float *)(vertex * 16 + (int)vertices);
            v[1] = y;
            v[0] = 0;
            v[2] = z;
            t = (float *)(vertex * 8 + (int)uvs);
            t[0] = z / diameter + 0.5f;
            t[1] = y / height + 0.5f;
            {
                int next;
                int next_prev;

                if (i < 29) {
                    next = vertex + 1;
                    next_prev = vertex - 29;
                } else {
                    next = ring * 30;
                    next_prev = (ring - 1) * 30;
                }
                indices[n++] = vertex - 30;
                indices[n++] = next;
                indices[n++] = vertex;
                indices[n++] = next;
                indices[n++] = vertex - 30;
                indices[n++] = next_prev;
            }
            vertex++;
        }
    }
    faces = vertex;
    for (i = 0; i < faces; i++) {
        vertices[(faces + i) * 4] = vertices[i * 4];
        vertices[(faces + i) * 4 + 1] = vertices[i * 4 + 1];
        vertices[(faces + i) * 4 + 2] = vertices[i * 4 + 2];
    }
    for (i = 0; i < faces * 2; i++)
        uvs[faces * 2 + i] = uvs[i];
    for (i = 0; i < n; i += 3) {
        indices[n + i] = indices[i + 2] + faces;
        indices[n + i + 1] = indices[i + 1] + faces;
        indices[n + i + 2] = indices[i] + faces;
    }
    mem_layer_push(9, 0);
    mesh_colour = *(Rgba *)colour;
    clump = ((MeshClumpFn)model_create_mesh_clump)(360, vertices, 600, (short *)indices, uvs, 54, mesh_colour, 0, 0);
    mem_layer_pop(9);
    actor_build_model_instance(actor, clump);
    if (indices)
        mem_free_tracked(indices);
    if (vertices)
        mem_free_tracked(vertices);
    if (uvs)
        mem_free_tracked(uvs);
}
