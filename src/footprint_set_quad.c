/* footprint_set_quad 0x1b24c0: UNCHECKED (match_check.py: NO MATCH, 14 words differ, ours 24 words, original 24; the same instructions, but ours hoists
 * the vertex+12 address above the colour spill and schedules the position's three local stores earlier). Fills one footprint vertex (36 bytes): the position (+0), the colour bytes (+0x0c),
 * and two floats at +0x1c and +0x20 (texture coordinates; inferred). */
#include "footprint.h"

void footprint_set_quad(FootprintVertex *vertex, FootprintColour colour, float u, float v, float x, float y, float z)
{
    RwV3d position;
    unsigned char *c;

    position.x = x;
    position.y = y;
    position.z = z;
    c = &vertex->r;
    c[0] = colour.r;
    c[1] = colour.g;
    c[2] = colour.b;
    c[3] = colour.a;
    *(float *)((char *)vertex + 0x1c) = u;
    *(float *)((char *)vertex + 0x20) = v;
    *(RwV3d *)vertex = position;
}
