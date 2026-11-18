/* debug_draw_cylinder 0x1aac80: UNCHECKED (match_check.py: NO MATCH, 37 words differ, ours 146 words, original
 * 146; second-scheduler order only: the prologue's uv0/top address registers and the `ori s6`/`addiu s8` and
 * `daddu s1,sp`/`li s4,40` pairs, the cos base's hi/lo halves around `li a0,20`, and the divide stall, which the
 * original fills with `addiu s0,36`, `daddu a1,s7`, `addiu s5,1` and the two call-argument reloads before `mflo`,
 * ours with the at-loads and the first stores only).
 * The original's stack layout (verified from the offsets; which temporary each slot is, inferred): indices sp+0, vertices sp+240, the vertex's xz pair sp+1680, colour sp+1696, top sp+1712, uv1 sp+1728, position sp+1744, uv0 sp+1760, four addresses of temporaries sp+1776-1788.
 * The debug view's wireframe cylinder (the port's note; collision_cylinder_bounds calls it with the body's position, step and radius): 20 segments round the
 * point `at`; each makes a bottom and a top vertex (at.x + radius * cos, at.y, at.z + radius * sin, and the top at at.y + height), white with alpha 0 and uv 0 (debug_line_vertex_set),
 * and three edges (2i, 2i + 1), (2i, (2i + 2) % 40), (2i + 1, (2i + 3) % 40); then transforms the 40 vertices (rw_im3d_transform), and if that works draws the 120
 * indices as lines and ends the batch. Verified from the words; the parameter roles and the table names are inferred. */
#include "maths.h"
#include "renderware.h"
#include "system.h"

typedef struct {
    float spot[4];
    union {
        float scaled[4];
        unsigned char colour[4];
    } c;
    union {
        float dir[4];
        float top[4];
    } d;
    union {
        float atxy[4];
        float uv1[4];
    } u;
    float position[4];
    float uv0[4];
} CylTemps;

void debug_draw_cylinder(RwV3d *at, float height, float radius)
{
    short indices[120];
    Im3DVertex vertices[40];
    Im3DVertex *vertex;
    short *index;
    CylTemps t;
    int i;
    int n;
    register int lit asm("$22") = 0xffffff;   /* nudge: target keeps 0xffffff in s6 */

    index = indices;
    n = 0;
    for (i = 0; i < 20; i++) {
        register float *st asm("$3");   /* nudge: build both table bases before the division */
        register float *ct asm("$8");
        register float sv asm("$f1");   /* nudge: sin and cos table loads in the original's registers */
        register float cv asm("$f0");
        register float ax asm("$f5");   /* nudge: original loads at.x in f5 and at.z in f4 */
        register float az asm("$f4");
        int angle;
        int scaled = i * 2048;
        int divisor = 20;

        st = sin_table;
        asm volatile("");
        ct = cos_table;
        asm volatile("");
        asm("" : "=r"(scaled) : "0"(scaled));   /* nudge: scheduler priority for the index product */
        angle = (scaled / divisor) & TURN_MASK;

        ax = at->x;
        az = at->z;
        asm volatile("" ::: "memory");   /* nudge: scheduler tie */
        t.u.atxy[0] = ax;
        t.u.atxy[1] = az;
        t.position[1] = at->y;
        asm("");   /* nudge: barrier before the uv0 store; places one stall store in the target slot */
        t.uv0[0] = 0;
        vertex = &vertices[n];
        t.uv0[1] = 0;
        sv = st[angle];
        asm volatile("");   /* nudge: keep the sin table's load before the cos table's */
        cv = ct[angle];
        asm("" : "=f"(cv) : "0"(cv));   /* nudge: scheduler priority for the cos-table load */
        asm volatile("" : : "m"(t.u.atxy[0]), "m"(t.u.atxy[1]));
        t.d.dir[0] = cv;
        t.d.dir[1] = sv;
        t.c.scaled[0] = radius * t.d.dir[0];
        t.c.scaled[1] = radius * t.d.dir[1];
        t.spot[0] = t.u.atxy[0] + t.c.scaled[0];
        t.spot[1] = t.u.atxy[1] + t.c.scaled[1];
        {
            register int dark asm("$2") = -1;   /* nudge: first block's -1 in v0 */
            t.c.colour[1] = dark;
            t.c.colour[0] = dark;
        }
        t.c.colour[2] = lit;
        t.c.colour[3] = 0;
        t.position[0] = t.spot[0];
        t.position[2] = t.spot[1];
        debug_line_vertex_set(vertex, (unsigned char *)t.c.colour, (RwV3d *)&t.position[0], t.uv0);
        t.d.top[0] = t.spot[0];
        t.d.top[1] = at->y + height;
        t.d.top[2] = t.spot[1];
        {
            register int dark asm("$8") = -1;   /* nudge: second block's -1 in t0 */
            t.c.colour[1] = dark;
            t.c.colour[0] = dark;
        }
        t.c.colour[2] = lit;
        t.c.colour[3] = 0;
        t.u.uv1[0] = 0;
        t.u.uv1[1] = 0;
        debug_line_vertex_set(vertex + 1, (unsigned char *)t.c.colour, (RwV3d *)&t.d.top[0], t.u.uv1);
        index[0] = n;
        asm("" : "=f"(ax) : "0"(ax));   /* nudge: scheduler priority in the index-store block */
        index[1] = n + 1;
        index[2] = n;
        index[3] = (n + 2) % 40;
        index[4] = n + 1;
        asm("" : "=r"(i) : "0"(i));   /* nudge: scheduler priority for the loop counter */
        index[5] = (n + 3) % 40;
        index += 6;
        n += 2;
    }
    if (rw_im3d_transform(vertices, 40, 0, 0)) {
        rw_im3d_render_lines(1, indices, 120);
        RwIm3DEnd();
    }
}
