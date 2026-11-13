/* fx_im3d_queue_triangle_list 0x189ea0: appends a BSP polygon list's triangles to the immediate-mode queue at
 * 0x331610, one 0x24-byte vertex per corner with the corner's colour modulated by its polygon's material tint;
 * flushes the queue first whenever the material changes and once 197 vertices are queued, and returns nothing
 * (inferred from the words; the roles from the port's note). */
#include "bsp.h"
#include "renderware.h"

void fx_im3d_queue_triangle_list(BspPolygon *polygon)
{
    Im3DVertex *out = &fx_im3d_vertices[fx_im3d_vertex_count];
    RwRGBA tint;
    int i;

    while (polygon != 0) {
        if (polygon->material != fx_im3d_source) {
            fx_im3d_flush();
            out = fx_im3d_vertices;
            fx_im3d_source = polygon->material;
        }
        tint = polygon->material->colour;
        i = 0;
    next_vertex:
        {
            BspVertex *vertex = &polygon->vertices[i];
            RwRGBA corner;
            RwRGBA base;
            RwRGBA shaded;
            RwV3d vec;

            corner = *(RwRGBA *)vertex->colour;
            base = tint;
            shaded = colour_modulate_rgba(corner, base);
            vec.x = vertex->position.x;
            vec.y = vertex->position.y;
            vec.z = vertex->position.z;
            out->position = vec;
            vec.x = vertex->normal.x;
            vec.y = vertex->normal.y;
            vec.z = vertex->normal.z;
            out->normal = vec;
            out->colour[0] = shaded.red;
            out->colour[1] = shaded.green;
            out->colour[2] = shaded.blue;
            out->colour[3] = shaded.alpha;
            out->u = vertex->u;
            out->v = vertex->v;
            i++;
            fx_im3d_vertex_count++;
            out++;
        }
        if (i < 3)
            goto next_vertex;
        if (fx_im3d_vertex_count >= 197) {
            fx_im3d_flush();
            out = fx_im3d_vertices;
            fx_im3d_source = polygon->material;
        }
        polygon = polygon->next;
    }
}
