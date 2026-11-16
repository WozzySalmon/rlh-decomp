/* footprint_set_quad 0x1b24c0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
 * Fills one footprint vertex: its position, its colour bytes (+0x0c) and the texture coordinates u and v (+0x1c,
 * +0x20; inferred). The original's stack frame keeps the colour argument's copy at 0(sp) and the 12-byte position
 * at 16(sp), copied to the vertex with ldl/ldr/sdl/sdr + lw/sw (verified: the disassembly). */
#include "footprint.h"

void footprint_set_quad(FootprintVertex *vertex, FootprintColour colour, float u, float v, float x, float y, float z)
{
    /* The stores inside one block, and the colour bytes through a base of their own: so the position's spill comes
     * after the u/v stores and the colour bytes keep the original's base register (decomp-permuter, 2026-11-10). */
    unsigned char *c;

    do {
        c = &vertex->r;
        c[0] = colour.r;
        c[1] = colour.g;
        c[2] = colour.b;
        c[3] = colour.a;
        vertex->u = u;
    } while (0);
    vertex->v = v;
    {
        RwV3d position = { x, y, z };
        vertex->pos = position;
    }
}
