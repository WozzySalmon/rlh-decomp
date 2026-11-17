/* iris_door_build_mesh 0x1b4b50: UNCHECKED (match_check.py: NO MATCH, 27 words differ, ours 391 words, original
 * 391, first at +0xc4; left: the loop entry's three-word rotation at +0xc4 (ours emits `at = deform` after
 * `point = 0` but before loop.c's two hoisted addius `ring + 1` and `ring - 1`, the original after both: those
 * two are created after the source's copy, and the second scheduler breaks a priority tie on source order, so
 * ours issues the copy second), the tail's index register (ours keeps `i` in t0, the original t5: there the
 * first tail loop's guard and the `faces * 2` read `vertex` (t4), where ours reads the frame ring's loop.c BIV
 * (t3) that cse2 folds `faces` to, which also leaves the three words at +0x488/+0x4cc/+0x4d0 in a1 not a2), and
 * the clump call's argument order (ours puts 54 in the jal's delay slot and the colour's mask before it, the
 * original the reverse, 6 words). The first tail loop is a guard and a do/while (as the original's `blez` guard
 * shows), which is worth 5 words: with a plain `for` the tail index comes out in a2. The counters
 * and the outer loop's increment land as the original's because of the one asm on `ring` before the tail loops
 * (nudge, below): global-alloc ranks a value by floor_log2(refs) * refs / live_length, and the ten references it
 * adds carry ring past the point counter, so ring takes t5 and point t6. Before that the file was 49 words off,
 * with ring t6 and point t5 and that swap carried through the frame ring and the tail's copy loops.)
 * Builds the iris
 * door's disc mesh: five rings of 30 vertices (ring r scaled by radius * r / 4 from the blade directions), a sixth ring
 * of 30 on a square frame of the door (radius by radius * ellipse_ratio), triangle indices between
 * neighbouring rings (900 per face), then the same vertices, texture coordinates and reversed triangles again for the
 * back face (360 vertices, 600 triangles in all), and makes a clump from them (texture 54) and builds the
 * actor's model instance from it (inferred: function-notes; the allocation sizes, constants and calls verified from
 * the words). The ring loop's blade is reached as deform + point * 16 with the fields at +0x20..+0x28, the form the
 * original's single pointer and 32/36/40 offsets show (verified from the words); the record's radius is read where it
 * is used rather than cached, in the five-ring loop (the original loads deform + 0 three times per vertex there,
 * verified) and cached once in the frame ring's block, as the original's four preheader loads show. The frame ring's
 * counter is the same `point` variable as the inner loop's (inferred: the original's frame-ring counter is in t6,
 * the point counter's register, and it gives the original's words for every use; the value it holds there, 0..29,
 * and the 30 it ends on are the ones the old local `i` held). The third argument is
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

        for (point = 0, at = deform; point < 30; point++) {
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
    /* nudge: ten input operands naming `ring`, which emits no instruction; they raise ring's allocator priority
     * (floor_log2(refs) * refs / live_length) past the point counter's, so global-alloc gives ring t5 and point t6
     * as the original's code has them (16 words). Nothing is read or written. */
    asm volatile("" : : "r"(ring), "r"(ring), "r"(ring), "r"(ring), "r"(ring), "r"(ring), "r"(ring), "r"(ring),
                 "r"(ring), "r"(ring));
    faces = vertex;
    i = 0;
    if (vertex > 0) {
        do {
            vertices[(faces + i) * 4] = vertices[i * 4];
            vertices[(faces + i) * 4 + 1] = vertices[i * 4 + 1];
            vertices[(faces + i) * 4 + 2] = vertices[i * 4 + 2];
            i++;
        } while (i < faces);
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
