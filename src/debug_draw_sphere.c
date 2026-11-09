/* debug_draw_sphere 0x1ab250: UNCHECKED (match_check.py: NO MATCH, 160 words differ, ours 157 words, original 167; first translation: the structure (12 rings of 16, the index pairs) is read from the words but the frame (8736 against ours 8704), the temporaries and the scheduling differ). 3 runs.
 * The debug view's wireframe sphere (the port's note; debug_draw_sphere_white passes white): 12 latitude rings of 16 vertices each, the ring at angle
 * (lat * 500 / 12 - 230) of the 2048-step turn, vertex positions centre + radius * (cos(lat) * cos(seg), sin(lat), cos(lat) * sin(seg)) with seg = 128 steps
 * apart; each vertex is coloured (debug_line_vertex_set: the red, green, blue bytes, alpha 255, uv 0). Edges: each vertex to the next one round its ring, and
 * (below the last ring) to the vertex 16 on. Then transforms the 192 vertices and, if that works, draws the 736 indices as lines and ends the batch.
 * Verified from the words; the angle origin and the parameter roles are inferred. */
#include "maths.h"
#include "renderware.h"
#include "system.h"

void debug_draw_sphere(RwV3d *centre, unsigned char red, unsigned char green, unsigned char blue, float radius)
{
    Im3DVertex vertices[192];
    short indices[736];
    unsigned char colour[4];
    RwV3d position;
    float uv[2];
    int lat;
    int seg;
    int v;
    int n;

    v = 0;
    n = 0;
    for (lat = 0; lat < 12; lat++) {
        int angle = (lat * 500 / 12 - 230) & TURN_MASK;
        float sin_lat = sin_table[angle];
        float cos_lat = cos_table[angle];
        float lift = radius * sin_lat;

        for (seg = 0; seg < 16; seg++) {
            int turn = (seg << 7) & TURN_MASK;
            float ring_x = cos_lat * cos_table[turn];
            float ring_z = cos_lat * sin_table[turn];

            position.x = centre->x + radius * ring_x;
            position.y = centre->y + lift;
            position.z = centre->z + radius * ring_z;
            colour[0] = red;
            colour[1] = green;
            colour[2] = blue;
            colour[3] = 255;
            uv[0] = 0;
            uv[1] = 0;
            debug_line_vertex_set(&vertices[v], colour, &position, uv);
            v++;
            indices[n] = v - 1;
            indices[n + 1] = seg < 15 ? v : v - 16;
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
