/* shadow_im2d_vertex_set 0x1544d0: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 24 words, original
 * 24; the colour word's spill and the vertex colour pointer take the other two integer registers).
 * A stack-only
 * scratch record at sp+0 with 12 named padding bytes puts the colour word at sp+0 and the position at sp+16.
 * Writes a border vertex: the colour word's bytes 2, 1, 0, 3 as its colour, u and
 * v, and the position.
 * The colour is held at sp+0 and the position at sp+16 in the original (verified from its words). A stack-only
 * record with named padding gives that layout while keeping the shared header's unsigned int parameter.
 * The do/while(0) around the u and v stores keeps the position stores behind them, as in the original. */
#include "shadow.h"

typedef struct {
    unsigned int colour;      /* the incoming colour word, read back a byte at a time */
    char reserved[12];        /* padding: keeps the position at sp+16, as in the original */
    RwV3d position;
} ShadowVertexScratch;

void shadow_im2d_vertex_set(ShadowBorderVertex *vertex, unsigned int colour, float u, float v, float x, float y, float z)
{
    ShadowVertexScratch scratch;
    unsigned char *d;

    scratch.colour = colour;
    d = vertex->colour;
    d[0] = ((unsigned char *)&scratch.colour)[2];
    d[1] = ((unsigned char *)&scratch.colour)[1];
    d[2] = ((unsigned char *)&scratch.colour)[0];
    d[3] = ((unsigned char *)&scratch.colour)[3];
    /* nudge: the block keeps the position stores after the texture stores, as the original orders them (14 words
     * without) */
    do {
        vertex->u = u;
        vertex->v = v;
    } while (0);
    scratch.position.x = x;
    scratch.position.y = y;
    scratch.position.z = z;
    vertex->position = scratch.position;
}
