/* shadow_im2d_vertex_set 0x1544d0: UNCHECKED (match_check.py: NO MATCH, 14 words differ, ours 24 words, original
 * 24; GCC schedules the colour word's spill and the position's x store early and the u and v stores late, where
 * the original keeps the source order (the forms with separate locals, a source pointer, byte temporaries and
 * direct field stores are as far off or further); 2026-11-20: was a forced match, its three empty asms dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: a stack-only scratch record at sp+0 with 12 named
 * padding bytes puts the colour word at sp+0 and the position at sp+16, and three empty asm memory statements keep
 * the original store order; no header change needed.
 * Writes a border vertex: the colour word's bytes 2, 1, 0, 3 as its colour, u and
 * v, and the position.
 * The colour is held at sp+0 and the position at sp+16 in the original (verified from its words). A stack-only
 * record with named padding gives that layout while keeping the shared header's unsigned int parameter.
 * The three empty asm statements are nudges: they hold the frame write first, the byte reads after the pointer's
 * addiu, and the position writes after u and v. */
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
    vertex->u = u;
    vertex->v = v;
    scratch.position.x = x;
    scratch.position.y = y;
    scratch.position.z = z;
    vertex->position = scratch.position;
}
