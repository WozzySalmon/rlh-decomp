/* footprint_set_quad 0x1b24c0: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 24 words, original 24; the same instructions, but the original spills the
 * position's three floats to its stack slot after the u/v stores, and ours before them; the first two instructions are
 * swapped and the colour bytes load and hold their base pointer in the other order).
 * Fills one footprint vertex (36 bytes): the position (+0), the colour bytes (+0x0c), and two floats at +0x1c and
 * +0x20 (texture coordinates; inferred). The original's stack frame keeps the colour argument's copy at 0(sp) and
 * the 12-byte position at 16(sp), copied to the vertex with ldl/ldr/sdl/sdr + lw/sw (verified: the disassembly). */
#include "footprint.h"

void footprint_set_quad(FootprintVertex *vertex, FootprintColour colour, float u, float v, float x, float y, float z)
{
    unsigned char *c;

    c = &vertex->r;
    c[0] = colour.r;
    c[1] = colour.g;
    c[2] = colour.b;
    c[3] = colour.a;
    *(float *)((char *)vertex + 0x1c) = u;
    *(float *)((char *)vertex + 0x20) = v;
    {
        RwV3d position = { x, y, z };
        *(RwV3d *)vertex = position;
    }
}
