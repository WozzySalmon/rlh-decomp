/* model_mesh_arrays 0x1c1ec8: for a clump's first rendered atomic (or, with find_geometry, model_find_geometry's atomic) hands back whichever of its geometry, vertex count, vertices, normals, triangle count, triangles, first texture coordinates and frame matrix are asked for (non-zero pointers); returns 0 when there is no atomic, else 1. */
#include "model.h"

int model_mesh_arrays(void *clump, void **geometry_out, int *vertex_count, void **vertices, void **normals,
                      int *triangle_count, void **triangles, void **tex_coords, void **matrix, int find_geometry)
{
    void *atomic, *geometry;
    char *morph;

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
    if (vertex_count)
        *vertex_count = *(int *)((char *)geometry + 0x14);
    if (triangle_count)
        *triangle_count = *(int *)((char *)geometry + 0x10);
    if (normals) {
        morph = *(char **)((char *)geometry + 0x68);
        *normals = *(void **)(morph + 0x18);
    }
    if (vertices) {
        morph = *(char **)((char *)geometry + 0x68);
        *vertices = *(void **)(morph + 0x14);
    }
    if (triangles)
        *triangles = *(void **)((char *)geometry + 0x2c);
    if (tex_coords)
        *tex_coords = *(void **)((char *)geometry + 0x34);
    if (matrix)
        *matrix = (char *)ATOMIC_FRAME(atomic) + 0x10;
    return 1;
}
