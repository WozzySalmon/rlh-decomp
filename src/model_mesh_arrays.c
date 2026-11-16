/* model_mesh_arrays 0x1c1ec8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the vertex count
 * read into a local before its test (the original's load is unconditional), the two morph lookups written as one
 * nested expression (no morph local), which also puts the atomic in a1 and the geometry in a0).
 * For a clump's first rendered atomic (or, with find_geometry, model_find_geometry's atomic) hands back whichever
 * of its geometry, vertex count, vertices, normals, triangle count, triangles, first texture coordinates and frame
 * matrix are asked for (non-zero pointers); returns 0 when there is no atomic, else 1. */
#include "model.h"

int model_mesh_arrays(void *clump, void **geometry_out, int *vertex_count, void **vertices, void **normals,
                      int *triangle_count, void **triangles, void **tex_coords, void **matrix, int find_geometry)
{
    void *atomic;
    void *geometry;

    if (!clump)
        return 0;
    if (find_geometry)
        atomic = model_find_geometry(clump);
    else
        atomic = model_first_atomic(clump);
    if (!atomic)
        return 0;
    geometry = ATOMIC_GEOMETRY(atomic);
    if (geometry_out)
        *geometry_out = geometry;
    {
        int count = *(int *)((char *)geometry + 0x14);   /* read before the test: the original's load is unconditional too */

        if (vertex_count)
            *vertex_count = count;
    }
    if (triangle_count)
        *triangle_count = *(int *)((char *)geometry + 0x10);
    if (normals)
        *normals = *(void **)(*(char **)((char *)geometry + 0x68) + 0x18);
    if (vertices)
        *vertices = *(void **)(*(char **)((char *)geometry + 0x68) + 0x14);
    if (triangles)
        *triangles = *(void **)((char *)geometry + 0x2c);
    if (tex_coords)
        *tex_coords = *(void **)((char *)geometry + 0x34);
    if (matrix)
        *matrix = &((RwFrame *)ATOMIC_FRAME(atomic))->modelling;
    return 1;
}
