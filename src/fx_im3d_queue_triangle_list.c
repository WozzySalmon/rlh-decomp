/* fx_im3d_queue_triangle_list 0x189ea0: NO MATCH (match_check.py, 2026-11-19: 12 words differ, ours 134 words,
 * original 134; replays: gate.py swap SAME). Appends a BSP polygon list's triangles to the immediate-mode queue at
 * 0x331610, one 0x24-byte vertex per corner with the corner's colour modulated by its polygon's material tint;
 * flushes the queue first whenever the material changes and once 197 vertices are queued (inferred from the words;
 * the roles from the port's note).
 *
 * All the instructions are the original's except three stack offsets: the original keeps the call's result
 * bytes at sp+32 and the two argument copies at sp+48 and sp+64; ours has the copies at sp+32 and sp+48 and the
 * result at sp+64 (open: what in the original holds sp+32 while the copies are placed and frees it before the call;
 * a returning inline wrapper, const/pure, argument expressions, sibling blocks and inline vertex helpers do not).
 * What gave the rest (verified by match_check):
 * - the colour bytes through a pointer to out->colour, inside a do { } while (0) block (a macro in the original,
 *   inferred): the original's out+12 induction register and its loop order (the permuter found the block);
 * - the vectors as (RwV3d){...} values: the original's float-by-float copy through a stack temporary;
 * - the colours passed through two locals of an inner block. */
#include "bsp.h"
#include "renderware.h"

void fx_im3d_queue_triangle_list(BspPolygon *polygon)
{
    Im3DVertex *out = &fx_im3d_vertices[fx_im3d_vertex_count];
    RwRGBA tint;
    RwRGBA shaded;
    BspVertex *vertex;
    int i;
    unsigned char *c;

    while (polygon != 0) {
        if (polygon->material != fx_im3d_source) {
            fx_im3d_flush();
            out = fx_im3d_vertices;
            fx_im3d_source = polygon->material;
        }
        tint = polygon->material->colour;
        for (i = 0; i < 3; i++) {
            vertex = &polygon->vertices[i];
            {
                RwRGBA corner = *(RwRGBA *)vertex->colour;
                RwRGBA base = tint;
                shaded = colour_modulate_rgba(corner, base);
            }
            out->position = (RwV3d){ vertex->position.x, vertex->position.y, vertex->position.z };
            out->normal = (RwV3d){ vertex->normal.x, vertex->normal.y, vertex->normal.z };
            do {
                c = out->colour;
                c[0] = shaded.red;
                c[1] = shaded.green;
                c[2] = shaded.blue;
                c[3] = shaded.alpha;
            } while (0);
            out->u = vertex->u;
            out->v = vertex->v;
            fx_im3d_vertex_count++;
            out++;
        }
        if (fx_im3d_vertex_count >= 197) {
            fx_im3d_flush();
            out = fx_im3d_vertices;
            fx_im3d_source = polygon->material;
        }
        polygon = polygon->next;
    }
}
