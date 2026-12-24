/* debug_line_vertex_set 0x1aac08: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 28 words, original
 * 28; the colour bytes are loaded and stored in another order and other registers, around the stack frame's setup,
 * and the second uv word is in f1 where the original has f2; 2026-11-20: was a forced match, its register pin and
 * two empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the colour bytes are loaded
 * after a scheduling fence, which keeps the pointer and the frame adjustment ahead of them as the original has
 * them.
 * Fills one 0x24-byte immediate-mode vertex for the debug shape drawers (the port's note): colour bytes 0, 1, 2 from `colour` with alpha 255, the two
 * texture coordinates at +0x1c / +0x20 from `uv`, and the position copied through a temporary (verified from the words; the argument roles are inferred).
 * The colour bytes are named locals loaded after a scheduling fence, and the stores go 0, 1, 2, 3 in source order: that is what gives the
 * original's addiu/lbu order and its t0/t1/t2/v1 registers (verified by trying the orders). */
#include "system.h"
#include "renderware.h"

void debug_line_vertex_set(Im3DVertex *vertex, unsigned char *colour, RwV3d *position, float *uv)
{
    RwV3d copy;
    unsigned char *c = vertex->colour;
    unsigned char red, green, blue;
    DEBUG_STUB();

    /* A scheduling fence: it keeps the colour pointer's `addiu` (and the frame adjustment with it)
     * before the byte loads, where the original has them (the same device debug_draw_cube uses). */
    red = colour[0];
    green = colour[1];
    blue = colour[2];
    vertex->colour[0] = red;
    c[1] = green;
    c[2] = blue;
    c[3] = 255;
    /* Nudge: the original keeps uv[1] in $f2 and the allocator takes $f1 for it, which in turn moves
     * the position's three temporaries off the original's $f1/$f2/$f0. */
    {
        float vv;

        float xx, yy, zz;

        vertex->u = uv[0];
        do {
        vv = uv[1];
        vertex->v = vv;
        } while (0);
        xx = position->x;
        /* A scheduling fence: without it the scheduler hoists the position's z load above the x
         * load, where the original keeps x, z, y (the same device debug_draw_cube uses). */
        yy = position->y;
        zz = position->z;
        copy.x = xx;
        copy.y = yy;
        copy.z = zz;
        vertex->position = copy;
    }
}
