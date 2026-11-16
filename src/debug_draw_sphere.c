/* debug_draw_sphere 0x1ab250: UNCHECKED (match_check.py: NO MATCH, 28 words differ, ours 167 words, original 167; the inner body's schedule: the original loads centre->y first and centre->x/z late, and stores position.y, the four colour bytes, direction and position in another order).
 * Was 32 before the inner loop's statement order (colour after direction, uv before position, position as x, z, y)
 * and the colour array's type: it is `signed char` because the original stores the alpha byte with addiu -1.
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

void debug_draw_sphere(RwV3d *centre, unsigned char red, unsigned char green, unsigned char blue, float radius)
{
    Im3DVertex vertices[192];
    short indices[736];
    signed char colour[4];
    RwV3d position;
    RwV3d scaled;
    RwV3d direction;
    float uv[2];
    int lat;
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

            direction.y = sin_lat;
            direction.x = cos_lat * cos_table[turn];
            direction.z = cos_lat * sin_table[turn];
            colour[0] = red;
            colour[1] = green;
            colour[2] = blue;
            colour[3] = 255;
            scaled.x = radius * direction.x;
            scaled.y = radius * direction.y;
            scaled.z = radius * direction.z;
            uv[0] = 0;
            uv[1] = 0;
            position.x = centre->x + scaled.x;
            position.z = centre->z + scaled.z;
            position.y = centre->y + scaled.y;
            debug_line_vertex_set(&vertices[v], (unsigned char *)colour, &position, uv);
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
