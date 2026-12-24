/* iris_door_build_mesh 0x1b4b50: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since its loops
 * are written plainly, over the arrays by index, and the vertex count is doubled at the end).
 * Builds the iris door's disc mesh: five rings of 30 vertices (ring r scaled by radius * r / 4 from the blade
 * directions), a sixth ring of 30 on a square frame of the door (radius by radius * ellipse_ratio), triangle
 * indices between neighbouring rings (900 per face), then the same vertices, texture coordinates and reversed
 * triangles again for the back face (360 vertices, 600 triangles in all), and makes a clump from them (texture
 * 54) and builds the actor's model instance from it (inferred: function-notes; the allocation sizes, constants
 * and calls verified from the words). The
 * third argument is truncated to a byte (the original's `andi` on it, verified); the header still declares it int. */
#include "iris_door.h"
#include "maths.h"
#include "mem.h"
#include "model.h"
#include "actor_create.h"
#include "system.h"

typedef void *(*MeshClumpFn)(int, float *, int, short *, float *, int, MeshColour, int, int);

typedef struct MeshCorner { float x, y, z, w; } MeshCorner;

/* The direction of a ring's point: deform->blades[point], reached from the record's start (verified: the original's
 * one pointer walks from there, with the fields at +0x20 on). */
#define BLADE(deform, point) (((IrisDoorDeform *)((char *)(deform) + (point) * 16))->blades[0])

void iris_door_build_mesh(Actor *actor, IrisDoorDeform *deform, int alpha)
{
    unsigned short *indices;
    float *vertices;
    MeshCorner *corners;            /* the vertices, four floats each */
    float *uvs;
    RwV2d *coords;                  /* the same as pairs */
    unsigned char colour[4];
    unsigned char a = alpha;
    unsigned char *colour_bytes;
    MeshColour mesh_colour;
    int ring;
    int point;
    int vertex;
    int n;
    void *clump;
    float zero;
    float one;
    float quarter;
    float turn;

    indices = mem_alloc_tracked(3600);
    vertices = mem_alloc_tracked(5760);
    corners = (MeshCorner *)vertices;
    uvs = mem_alloc_tracked(2880);
    coords = (RwV2d *)uvs;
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

        for (point = 0; point < 30; point++) {
            corners[vertex].x = scale * BLADE(deform, point).x;
            corners[vertex].y = scale * BLADE(deform, point).y;
            corners[vertex].z = scale * BLADE(deform, point).z;
            coords[vertex].x = corners[vertex].z / (deform->radius + deform->radius) + 0.5f;
            coords[vertex].y = corners[vertex].y / (deform->radius + deform->radius) + 0.5f;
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
        }
    }
    {
        float radius = deform->radius;
        float half_y = radius * deform->ellipse_ratio;
        float diameter = radius + radius;
        float height = half_y + half_y;
        float *v;
        float *t;
        int region;
        region = 0;

        for (point = 0; point < 30; point++) {
            float angle = point * turn;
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
        }
    }
    /* the back face: the same corners again, the triangles turned round */
    for (ring = 0; ring < vertex; ring++) {
        corners[vertex + ring].x = corners[ring].x;
        corners[vertex + ring].y = corners[ring].y;
        corners[vertex + ring].z = corners[ring].z;
    }
    for (ring = 0; ring < vertex * 2; ring++)
        uvs[vertex * 2 + ring] = uvs[ring];
    for (ring = 0; ring < n; ring += 3) {
        indices[n + ring] = indices[ring + 2] + vertex;
        indices[n + ring + 1] = indices[ring + 1] + vertex;
        indices[n + ring + 2] = indices[ring] + vertex;
    }
    vertex *= 2;   /* the original has it too (inferred): nothing reads it, but it decides which register the count gets */
    mem_layer_push(9, 0);
    mesh_colour = *(MeshColour *)colour;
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
