/* fx_im3d_queue_triangle_list 0x189ea0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, written
 * plainly as C++, where the temporaries of sibling blocks share stack slots).
 * Appends a BSP polygon list's triangles to the immediate-mode queue at
 * 0x331610, one 0x24-byte vertex per corner with the corner's colour modulated by its polygon's material tint;
 * flushes the queue first whenever the material changes and once 197 vertices are queued (inferred from the words;
 * the roles from the port's note). The colour's bytes are copied inside a do { } while (0), a macro in the original
 * (inferred): it gives the original's out + 12 register and loop order. */
#define BUILT_AS_CXX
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
            shaded = colour_modulate_rgba(*(RwRGBA *)vertex->colour, tint);
            {
                RwV3d v;

                v.x = vertex->position.x;
                v.y = vertex->position.y;
                v.z = vertex->position.z;
                out->position = v;
            }
            {
                RwV3d v;

                v.x = vertex->normal.x;
                v.y = vertex->normal.y;
                v.z = vertex->normal.z;
                out->normal = v;
            }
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
