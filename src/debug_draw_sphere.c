/* debug_draw_sphere 0x1ab250: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since file-local
 * static __inline__ helpers for the colour bytes and the uv pair put those stores in the original's scheduler
 * order).
 * The debug view's wireframe sphere (the port's note; debug_draw_sphere_white passes white): 12 latitude rings of 16 vertices each, the ring at angle
 * (lat * 500 / 12 - 230) of the 2048-step turn, vertex positions centre + radius * (cos(lat) * cos(seg), sin(lat), cos(lat) * sin(seg)) with seg = 128 steps
 * apart; each vertex is coloured (debug_line_vertex_set: the red, green, blue bytes, alpha 255, uv 0). Edges: each vertex to the next one round its ring, and
 * (below the last ring) to the vertex 16 on. Then transforms the 192 vertices and, if that works, draws the 736 indices as lines and ends the batch.
 * Verified from the words; the angle origin and the parameter roles are inferred. `direction` and `scaled` are locals
 * the original computes and stores but never reads back (its dead stores at sp+0x430 and sp+0x410 are what puts its
 * frame at 8736 bytes; verified from the words). */
#include "maths.h"
#include "renderware.h"
#include "system.h"

/* Inlining these two small writes puts the colour bytes early and the uv pair late in the scheduler's RTL
 * order, which is the order the original emits (verified from its words, 0x15c-0x1a0). */
static __inline__ void sphere_colour_set(unsigned char *c, unsigned char r, unsigned char g, unsigned char b, int a)
{
    c[0] = r;
    c[1] = g;
    c[2] = b;
    c[3] = a;
}

static __inline__ void sphere_uv_zero(float *uv)
{
    uv[0] = 0;
    uv[1] = 0;
}

void debug_draw_sphere(RwV3d *centre, unsigned char red, unsigned char green, unsigned char blue, float radius)
{
    Im3DVertex vertices[192];
    short indices[736];
    unsigned char colour[4];
    RwV3d position;
    RwV3d scaled;
    Im3DVertex *vertex;         /* the vertex this pass fills */
    RwV3d direction;
    float uv[2];
    float px, py, pz;
    int lat;
    float cos_copy;             /* a copy of cos_lat the z product reads */
    int seg;
    int v;
    int n;

    v = 0;
    n = 0;
    for (lat = 0; lat < 12; lat++) {
        int angle = (lat * 500 / 12 - 230) & TURN_MASK;
        float cos_lat = cos_table[angle];
        float sin_lat = sin_table[angle];
        float lift = radius * sin_lat;

        for (seg = 0; seg < 16; seg++) {
            int turn = (seg << 7) & TURN_MASK;

            sphere_colour_set(colour, red, green, blue, 255);
            direction.x = cos_lat * cos_table[turn];
            direction.y = sin_lat;
            cos_copy = cos_lat;
            direction.z = cos_copy * sin_table[turn];
            scaled.x = radius * direction.x;
            scaled.y = radius * direction.y;
            scaled.z = radius * direction.z;
            px = scaled.x + centre->x;
            position.x = px;
            vertex = &vertices[v];
            py = scaled.y + centre->y;
            position.y = py;
            pz = scaled.z + centre->z;
            position.z = pz;
            sphere_uv_zero(uv);
            debug_line_vertex_set(vertex, colour, &position, uv);
            v++;
            indices[n] = v - 1;
            if (seg < 15)
                indices[n + 1] = v;
            else
                indices[n + 1] = v - 16;
            n += 2;
            if (lat < 11) {
                indices[n] = indices[n - 2];
                indices[n + 1] = indices[n - 2] + 16;
                n += 2;
            }
        }
    }
    if (rw_im3d_transform(vertices, 192, 0, 0)) {
        rw_im3d_render_lines(1, indices, 736);
        RwIm3DEnd();
    }
}
