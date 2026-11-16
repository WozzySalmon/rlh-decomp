/* footprint_set_quad 0x1b24c0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
 * Fills one footprint vertex (36 bytes): the position (+0), the colour bytes (+0x0c), and two floats at +0x1c and
 * +0x20 (texture coordinates; inferred). The original's stack frame keeps the colour argument's copy at 0(sp) and
 * the 12-byte position at 16(sp), copied to the vertex with ldl/ldr/sdl/sdr + lw/sw (verified: the disassembly). */
#include "footprint.h"

void footprint_set_quad(FootprintVertex *vertex, FootprintColour colour, float u, float v, float x, float y, float z)
{
    /* The second float's offset and the vertex go through locals set inside a block: with them the position's
     * spill comes after the u/v stores and the colour bytes keep the original's base register
     * (decomp-permuter, 2026-11-10). */
    int v_offset;
    unsigned char *c;
    FootprintVertex *quad;

    do {
        c = &vertex->r;
        v_offset = 0x20;
        c[0] = colour.r;
        c[1] = colour.g;
        c[2] = colour.b;
        c[3] = colour.a;
        *(float *)((char *)vertex + 0x1c) = u;
        quad = vertex;
    } while (0);
    *(float *)((char *)quad + v_offset) = v;
    {
        RwV3d position = { x, y, z };
        *(RwV3d *)vertex = position;
    }
}
