/* shadow_im2d_vertex_set 0x1544d0: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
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
    do {    /* nudge: the byte swap in a block of its own (a macro's, presumably) */
        unsigned char *c = (unsigned char *)&scratch.colour;

        d = vertex->colour;
        d[0] = c[2];
        d[1] = c[1];
        d[2] = c[0];
        d[3] = c[3];
    } while (0);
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
