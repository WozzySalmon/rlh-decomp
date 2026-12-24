/* debug_line_vertex_set 0x1aac08: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the colour
 * and the position are stored by do-while macros).
 * Fills one 0x24-byte immediate-mode vertex for the debug shape drawers (the port's note): colour bytes 0, 1, 2 from
 * `colour` with alpha 255, the two texture coordinates at +0x1c / +0x20 from `uv`, and the position copied through a
 * temporary (verified from the words; the argument roles are inferred). */
#include "system.h"
#include "renderware.h"

/* The colour, opaque. (Macros, as RenderWare's vertex setters are: each one's do-while shows in the code.) */
#define SET_COLOUR(dst, c) \
    do { \
        unsigned char *to = (dst); \
        unsigned char red = (c)[0]; \
        unsigned char green = (c)[1]; \
        unsigned char blue = (c)[2]; \
        to[0] = red; \
        to[1] = green; \
        to[2] = blue; \
        to[3] = 255; \
    } while (0)
/* Stores a point through a copy of it. */
#define SET_POINT(o, p) \
    do { \
        RwV3d at; \
        at.x = (p)->x; \
        at.y = (p)->y; \
        at.z = (p)->z; \
        (o) = at; \
    } while (0)

void debug_line_vertex_set(Im3DVertex *vertex, unsigned char *colour, RwV3d *position, float *uv)
{
    SET_COLOUR(vertex->colour, colour);
    vertex->u = uv[0];
    vertex->v = uv[1];
    SET_POINT(vertex->position, position);
}
