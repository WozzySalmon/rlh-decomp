/* iris_door_build_mesh 0x1b4b50: UNCHECKED (match_check.py: NO MATCH, 1 word differs, ours 391 words, original
 * 391; the second tail loop's guard reads a0 where the original reads a2). The five-ring loop sets ring_next and
 * ring_prev as source statements before the blade-pointer copy, and its latch assigns ring from ring_next and
 * breaks at 5, giving the original's order at +0xc4. The tail loops count in ring, reset to 0 after the frame
 * ring. A pinned copy of the vertex count, made with an empty tied asm just after the frame ring, keeps the
 * original's t4 copy in the loop exit's delay slot; it holds the same value as vertex and feeds the two doubled
 * strides. A tied empty asm on the first tail loop's counter with a $5 clobber keeps a1 busy while global-alloc
 * places the doubled stride in a2. A tied empty asm on faces with a $13 clobber before the index loop keeps the
 * third loop's index and stride registers as the original's. The blade walk is a plain pointer here; pinning it
 * to $9 moved one word elsewhere. The three tail loops still copy the same elements, uvs and index words as the
 * starting file.
 * Builds the iris door's disc mesh: five rings of 30 vertices (ring r scaled by radius * r / 4 from the blade
 * directions), a sixth ring of 30 on a square frame of the door (radius by radius * ellipse_ratio), triangle
 * indices between neighbouring rings (900 per face), then the same vertices, texture coordinates and reversed
 * triangles again for the back face (360 vertices, 600 triangles in all), and makes a clump from them (texture
 * 54) and builds the actor's model instance from it (inferred: function-notes; the allocation sizes, constants
 * and calls verified from the words). The ring loop's blade is reached as deform + point * 16 with the fields at
 * +0x20..+0x28, the form the original's single pointer and 32/36/40 offsets show (verified from the words); the
 * record's radius is read where it is used rather than cached, in the five-ring loop (the original loads deform
 * + 0 three times per vertex there, verified) and cached once in the frame ring's block, as the original's four
 * preheader loads show. The frame ring's counter is the same `point` variable as the inner loop's (inferred: the
 * original's frame-ring counter is in t6, the point counter's register, and it gives the original's words for
 * every use; the value it holds there, 0..29, and the 30 it ends on are the ones the old local `i` held). The
 * third argument is truncated to a byte (the original's `andi` on it, verified); the header still declares it
 * int. */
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
    register int faces asm("$12"); /* nudge: keep the tail count off the frame loop's counter */
    int n;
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
    for (ring = 0;;) {
        int ring_next;
        int ring_prev;
        float scale = deform->radius * (zero + one * ((float)ring * quarter));
        IrisDoorDeform *at; /* the blade walk (the original keeps it in t1) */

        /* The counter's +1 and -1 are source statements, not values loop.c inserts after the pointer copy. */
        point = 0;
        ring_next = ring + 1;
        ring_prev = ring - 1;
        at = deform;
        for (; point < 30; point++) {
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
                    next_prev = ring_prev * 30;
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
        ring = ring_next;
        if (ring >= 5)
            break;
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
    asm volatile("" : "=r"(faces) : "0"(vertex)); /* nudge: copy the count without moving the latch insns */
    ring = 0;
    if (faces > 0) {
        do {
            asm volatile("" : "=r"(ring) : "0"(ring) : "$5"); /* nudge: a1 busy, so the doubled stride is in a2 */
            vertices[(vertex + ring) * 4] = vertices[ring * 4];
            vertices[(vertex + ring) * 4 + 1] = vertices[ring * 4 + 1];
            vertices[(vertex + ring) * 4 + 2] = vertices[ring * 4 + 2];
            ring++;
        } while (ring < vertex);
    }
    for (ring = 0; ring < faces * 2; ring++)
        uvs[faces * 2 + ring] = uvs[ring];
    asm volatile("" : "=r"(faces) : "0"(faces) : "$13"); /* nudge: keep the third loop's index registers */
    for (ring = 0; ring < n; ring += 3) {
        indices[n + ring] = indices[ring + 2] + vertex;
        indices[n + ring + 1] = indices[ring + 1] + vertex;
        indices[n + ring + 2] = indices[ring] + vertex;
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
