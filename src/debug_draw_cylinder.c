/* debug_draw_cylinder 0x1aac80: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since its pairs and
 * points sit in slots of their own block by block, the colour is split from one word, and the indices are counted by
 * a number, and it is built as C++).
 * The debug view's wireframe cylinder (the port's note; collision_cylinder_bounds calls it with the body's position,
 * step and radius): 20 segments round the point `at`; each makes a bottom and a top vertex (at.x + radius * cos,
 * at.y, at.z + radius * sin, and the top at at.y + height), white with alpha 0 and uv 0 (debug_line_vertex_set), and
 * three edges (2i, 2i + 1), (2i, (2i + 2) % 40), (2i + 1, (2i + 3) % 40); then transforms the 40 vertices
 * (rw_im3d_transform), and if that works draws the 120 indices as lines and ends the batch. Verified from the words;
 * the parameter roles and the table names are inferred. */
#define BUILT_AS_CXX
#include "maths.h"
#include "renderware.h"
#include "system.h"

/* A pair or a point in a 16-byte slot of its own, as the original keeps them. */
typedef struct { float x, y; } __attribute__((aligned(16))) PaddedPair;
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

#define WHITE 0xffffff00u     /* red, green, blue, alpha from the top byte down */

/* A colour's four bytes, red first. */
static __inline__ void split_colour(unsigned char *o, unsigned int colour)
{
    o[0] = colour >> 24;
    o[1] = colour >> 16;
    o[2] = colour >> 8;
    o[3] = colour;
}

void debug_draw_cylinder(RwV3d *at, float height, float radius)
{
    short indices[120];
    Im3DVertex vertices[40];
    int k = 0;
    Im3DVertex *vertex;
    int n = 0;
    int i;

    for (i = 0; i < 20; i++) {
        PaddedPair spot;

        vertex = &vertices[n];
        {
            PaddedPair work;             /* the way scaled, then the colour */
            PaddedPair way;
            PaddedPair centre;
            PaddedVec point;
            PaddedPair uv;

            int angle = i * 2048 / 20;

            way.x = cos_table[angle & TURN_MASK];
            way.y = sin_table[angle & TURN_MASK];
            centre.x = at->x;
            centre.y = at->z;
            work.x = radius * way.x;
            work.y = radius * way.y;
            spot.x = work.x + centre.x;
            spot.y = work.y + centre.y;
            point.v.x = spot.x;
            point.v.y = at->y;
            point.v.z = spot.y;
            uv.x = 0.0f;
            uv.y = 0.0f;
            split_colour((unsigned char *)&work, WHITE);
            debug_line_vertex_set(vertex, (unsigned char *)&work, &point.v, &uv.x);
        }
        {
            PaddedPair work;
            PaddedVec point;
            PaddedPair uv;

            point.v.x = spot.x;
            point.v.y = at->y + height;
            point.v.z = spot.y;
            split_colour((unsigned char *)&work, WHITE);
            uv.x = 0.0f;
            uv.y = 0.0f;
            debug_line_vertex_set(vertex + 1, (unsigned char *)&work, &point.v, &uv.x);
        }
        indices[k] = n;
        indices[k + 1] = n + 1;
        indices[k + 2] = n;
        indices[k + 3] = (n + 2) % 40;
        indices[k + 4] = n + 1;
        indices[k + 5] = (n + 3) % 40;
        k += 6;
        n += 2;
    }
    if (rw_im3d_transform(vertices, 40, 0, 0)) {
        rw_im3d_render_lines(1, indices, 120);
        RwIm3DEnd();
    }
}
