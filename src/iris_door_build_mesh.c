/* iris_door_build_mesh 0x1b4b50: UNCHECKED (match_check.py: NO MATCH, 383 words differ, ours 359 words, original 391; first translation, 2 runs: the ring part and the copy loops follow the words; the
 * frame ring's four-quadrant corner logic is a guess, and nothing is scheduled like the original). Builds the iris
 * door's disc mesh: five rings of 30 vertices (ring r scaled by radius * r / 4 from the blade directions), a sixth ring
 * of 30 on a square frame of the door (radius by radius * the record's +4 float), triangle indices between
 * neighbouring rings (900 per face), then the same vertices, texture coordinates and reversed triangles again for the
 * back face (360 vertices, 600 triangles in all), and makes a clump from them (texture 54) and builds the
 * actor's model instance from it (inferred: function-notes; the allocation sizes, constants and calls verified from
 * the words). */
#include "iris_door.h"
#include "maths.h"
#include "mem.h"
#include "model.h"
#include "actor_create.h"
#include "system.h"

void iris_door_build_mesh(Actor *actor, IrisDoorDeform *deform, int alpha)
{
    unsigned short *indices;
    float *vertices;
    float *uvs;
    unsigned char colour[4];
    float radius;
    int ring;
    int point;
    int vertex = 0;
    int n = 0;
    int faces;
    int i;
    void *clump;

    indices = mem_alloc_tracked(3600);
    vertices = mem_alloc_tracked(5760);
    uvs = mem_alloc_tracked(2880);
    memset(colour, 0, 4);
    colour[0] = 255;
    colour[1] = 255;
    colour[2] = 255;
    colour[3] = alpha;
    radius = *(float *)deform;
    for (ring = 0; ring < 5; ring++) {
        for (point = 0; point < 30; point++) {
            float scale = radius * (0.0f + 1.0f * ((float)ring * 0.25f));
            float *v = vertices + vertex * 4;
            float *t = uvs + vertex * 2;

            v[0] = scale * deform->blades[point].x;
            v[1] = scale * deform->blades[point].y;
            v[2] = scale * deform->blades[point].z;
            t[0] = v[0] / (radius + radius) + 0.5f;
            t[1] = v[1] / (radius + radius) + 0.5f;
            if (ring > 0) {
                int next = point < 29 ? vertex + 1 : ring * 30;
                int next_prev = point < 29 ? vertex - 29 : (ring - 1) * 30;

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
    {
        float half_y = radius * *(float *)((char *)deform + 4);
        int region = 0;

        for (point = 0; point < 30; point++) {
            float angle = point * 0.20943952f;
            int step = (int)(angle * 2048.0f / 6.2831855f);
            float y;
            float z;
            float *v = vertices + vertex * 4;
            float *t = uvs + vertex * 2;

            if (angle < 0.7853982f || angle > 5.497787f) {
                z = radius;
                y = half_y * sin_table[step & TURN_MASK];
                region = 0;
            } else if (angle < 2.3561945f) {
                y = half_y;
                z = radius * cos_table[step & TURN_MASK];
                region = 1;
            } else if (angle < 3.9269907f) {
                z = -radius;
                y = half_y * sin_table[step & TURN_MASK];
                region = 2;
            } else {
                y = -half_y;
                z = radius * cos_table[step & TURN_MASK];
                region = 3;
            }
            v[0] = 0;
            v[1] = y;
            v[2] = z;
            t[0] = z / (radius + radius) + 0.5f;
            t[1] = y / (half_y + half_y) + 0.5f;
            {
                int next = point < 29 ? vertex + 1 : 150;
                int next_prev = point < 29 ? vertex - 29 : 120;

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
    clump = model_create_mesh_clump(360, vertices, 600, (short *)indices, uvs, 54, *(unsigned int *)colour, 0, 0);
    mem_layer_pop(9);
    actor_build_model_instance(actor, clump);
    if (indices)
        mem_free_tracked(indices);
    if (vertices)
        mem_free_tracked(vertices);
    if (uvs)
        mem_free_tracked(uvs);
}
