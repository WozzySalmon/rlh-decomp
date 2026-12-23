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
    IrisDoorColour mesh_colour;
    unsigned char a = alpha;
    unsigned char *colour_bytes;
    IrisDoorDeform *at;
    int ring;
    int point;
    int vertex;
    int n;
    int next;
    int next_prev;
    int faces;
    int i;
    void *clump;
    float scale;
    float half_y;
    float angle;
    float y;
    float z;
    int region;
    int step;
    float *v;
    float *t;
    float one;

    indices = mem_alloc_tracked(3600);
    vertices = mem_alloc_tracked(5760);
    uvs = mem_alloc_tracked(2880);
    colour_bytes = colour;
    memset(colour_bytes, 0, 4);
    colour[2] = 255;
    colour[3] = a;
    colour[0] = 255;
    colour[1] = 255;
    vertex = 0;
    n = 0;
    one = 1.0f;
    asm volatile("" : "+f"(one));   /* nudge: experiment, keeps the original's mul by 1.0 */
    for (ring = 0; ring < 5; ring++) {
        scale = deform->radius * (0.0f + one * ((float)ring * 0.25f));
        at = deform;
        for (point = 0; point < 30; point++) {
            v = vertices + vertex * 4;
            t = uvs + vertex * 2;
            v[0] = scale * at->blades[0].x;
            v[1] = scale * at->blades[0].y;
            v[2] = scale * at->blades[0].z;
            t[0] = v[2] / (deform->radius + deform->radius) + 0.5f;
            t[1] = v[1] / (deform->radius + deform->radius) + 0.5f;
            if (ring > 0) {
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
    half_y = deform->radius * *(float *)((char *)deform + 4);
    region = 0;
    for (point = 0; point < 30; point++) {
        angle = point * 0.20943952f;
        step = (int)(angle * 2048.0f / 6.2831855f);
        if (angle < 0.7853982f || angle > 5.497787f) {
            z = deform->radius;
            if (region == 0)
                y = half_y * sin_table[step & TURN_MASK];
            else
                y = -half_y;
            region = 0;
        } else if (angle < 2.3561945f) {
            y = half_y;
            z = deform->radius;
            if (region == 1)
                z = deform->radius * cos_table[step & TURN_MASK];
            region = 1;
        } else if (angle < 3.9269907f) {
            z = -deform->radius;
            if (region == 2)
                y = half_y * sin_table[step & TURN_MASK];
            else
                y = half_y;
            region = 2;
        } else {
            y = -half_y;
            z = -deform->radius;
            if (region == 3)
                z = deform->radius * cos_table[step & TURN_MASK];
            region = 3;
        }
        v = vertices + vertex * 4;
        t = uvs + vertex * 2;
        v[0] = 0;
        v[1] = y;
        v[2] = z;
        t[0] = z / (deform->radius + deform->radius) + 0.5f;
        t[1] = y / (half_y + half_y) + 0.5f;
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
        vertex++;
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
    mesh_colour = *(IrisDoorColour *)colour;
    clump = model_create_mesh_clump(360, vertices, 600, (short *)indices, uvs, 54,
                                    *(unsigned int *)&mesh_colour, 0, 0);
    mem_layer_pop(9);
    actor_build_model_instance(actor, clump);
    if (indices)
        mem_free_tracked(indices);
    if (vertices)
        mem_free_tracked(vertices);
    if (uvs)
        mem_free_tracked(uvs);
}
