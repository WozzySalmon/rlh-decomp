/* debug_line_vertex_set 0x1aac08: UNCHECKED (match_check.py: NO MATCH, 14 words differ, ours 28 words, original 28
 * [the original's dead tail words not compared]; the original computes the colour pointer and the frame adjustment
 * before the byte loads and stores alpha before green, and allocates $f0-$f2 to uv[1], x, y in the other order).
 * Fills one 0x24-byte immediate-mode vertex for the debug shape drawers (the port's note): colour bytes 0, 1, 2 from `colour` with alpha 255, the two
 * texture coordinates at +0x1c / +0x20 from `uv`, and the position copied through a temporary (verified from the words; the argument roles are inferred).
 * The colour bytes are named locals and the stores go 0, 3, 2, 1 in that order: that is what gives the original's lbu t0/t2/v1 order and its stores
 * (verified by trying the orders). */
#include "system.h"
#include "renderware.h"

void debug_line_vertex_set(Im3DVertex *vertex, unsigned char *colour, RwV3d *position, float *uv)
{
    RwV3d copy;
    unsigned char *c = vertex->colour;
    unsigned char red = colour[0];
    unsigned char green = colour[1];
    unsigned char blue = colour[2];

    vertex->colour[0] = red;
    c[3] = 255;
    c[2] = blue;
    c[1] = green;
    *(float *)((char *)vertex + 0x1c) = uv[0];
    *(float *)((char *)vertex + 0x20) = uv[1];
    copy.x = position->x;
    copy.y = position->y;
    copy.z = position->z;
    vertex->position = copy;
}
