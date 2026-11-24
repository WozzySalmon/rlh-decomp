/* debug_draw_cube 0x1b0240: byte for byte the original's (match_check.py: MATCH, 2026-11-24, RenderWare
 * RwIm3DVertexSetPos/SetRGBA do-while macros).
 * Draws the debug wireframe cube of side `size` about `centre` in `colour`.
 * Sets the render states (texture raster 0, flat shade, depth test and write on), builds the 8 corners of
 * centre +- size / 2 with each vertex given colour bytes 2, 1, 0, 3, transforms them (rw_im3d_transform)
 * and, if that succeeds, draws the 12 edges as a line list with cube_edge_indices and ends the batch.
 * Verified from the words; the vertex layout beyond position and colour is open. */
#include "system.h"
#include "renderware.h"

/* nudge: RenderWare's RwIm3DVertexSetPos and RwIm3DVertexSetRGBA macro shapes
 * (do { ... } while (0) boundaries) keep the per-corner float schedule and
 * prevent hoisting the colour loop's address setup ahead of the corners. */
#define SET_POS(vert, _x, _y, _z) do { \
    corner.x = (_x); \
    corner.y = (_y); \
    corner.z = (_z); \
    (vert)->position = corner; \
} while (0)

#define SET_RGBA(vert, r, g, b, a) do { \
    unsigned char *_c = (vert)->colour; \
    _c[0] = (b); \
    _c[1] = (g); \
    _c[2] = (r); \
    _c[3] = (a); \
} while (0)

void debug_draw_cube(RwV3d *centre, unsigned char *colour, float size)
{
    float half = size * 0.5f;
    RwV3d pos;
    Im3DVertex vertices[8];
    RwV3d corner;
    int i;

    pos.x = centre->x;
    pos.y = centre->y;
    pos.z = centre->z;
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);

    SET_POS(&vertices[0], pos.x - half, pos.y - half, pos.z - half);
    SET_POS(&vertices[1], pos.x + half, pos.y - half, pos.z - half);
    SET_POS(&vertices[2], pos.x + half, pos.y - half, pos.z + half);
    SET_POS(&vertices[3], pos.x - half, pos.y - half, pos.z + half);
    SET_POS(&vertices[4], pos.x - half, pos.y + half, pos.z - half);
    SET_POS(&vertices[5], pos.x + half, pos.y + half, pos.z - half);
    SET_POS(&vertices[6], pos.x + half, pos.y + half, pos.z + half);
    SET_POS(&vertices[7], pos.x - half, pos.y + half, pos.z + half);

    for (i = 0; i < 8; i++)
        SET_RGBA(&vertices[i], colour[0], colour[1], colour[2], colour[3]);

    if (rw_im3d_transform(vertices, 8, 0, 0)) {
        rw_im3d_render_lines(1, cube_edge_indices, 24);
        RwIm3DEnd();
    }
}
