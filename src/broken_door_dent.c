/* broken_door_dent 0x1e7a80: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the column is
 * picked in the variable that later counts the triangles and vertices, the far face's cell is worked out twice in
 * the rows' first arm, and the VU0 normalize names only the vector as written).
 * Dents the broken door's mesh (verified: disassembly; roles inferred). The mesh is two faces of 117 vertices (a
 * grid 9 wide, 13 high; the second face 117 vertices on). Picks a column (2..5) and a row (2..9) that differ from
 * the last ones used, locks the geometry (flags 6) and pushes the z of the 3 x 3 vertices around that cell by depth
 * (centre), 3/4 depth (the four neighbours) and 1/2 depth (the diagonals), on both faces. It then shifts the y of
 * the other vertices of the cell's columns' rows by depth/10 (the cell's column) and depth/15 (the columns either
 * side), down above the cell's row and up below it, and the x of the columns by the same amounts along the row (the
 * "after the cell" test compares the column index with row + 1: as the original does). Then the normals are rebuilt
 * as iris_door_deform does, but with the z edge components times 3 and the first face's normals subtracted, the
 * second's added; each is normalised on VU0. */
#define BUILT_AS_CXX
#include "broken_door.h"
#include "model.h"
#include "camera_actor.h"
#include "renderware.h"
#include "system.h"
#include "maths.h"

OWN(0x41093c, int broken_door_last_column);
OWN(0x410940, int broken_door_last_row);

/* The unit vector of *v on VU0 (as camera_vu0_normalize, but in place: v must be 16-byte aligned with 16 bytes of room).
 * It names what it writes, v alone: the original keeps the normals' and the actor's addresses in registers over it
 * (verified). */
static inline void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%3)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%3)\n\t"
        : "=m"(v->x), "=m"(v->y), "=m"(v->z) : "r"(v), "m"(v->x), "m"(v->y), "m"(v->z));
}

void broken_door_dent(Actor *actor, float depth)
{
    RwV3d normal __attribute__((aligned(16)));
    void *geometry;
    int vertex_count;
    RwV3d *vertices;
    RwV3d *normals;
    int triangle_count;
    unsigned short (*triangles)[4];
    int column;
    int row;
    int i;
    int n;       /* the column picked, then a counter */

    do {
        n = rand_int_range(2, 6);
    } while (n == broken_door_last_column);
    broken_door_last_column = n;
    column = n;
    do {
        row = rand_int_range(2, 10);
    } while (row == broken_door_last_row);
    broken_door_last_row = row;
    model_mesh_arrays(actor->anim->clump, &geometry, &vertex_count, (void **)&vertices, (void **)&normals,
                      &triangle_count, (void **)&triangles, 0, 0, 1);
    RpGeometryLock(geometry, 6);
    {
        int j = column + row * 9;
        int k = j + 117;

        vertices[j].z += depth;
        vertices[j + 1].z += depth * 0.75f;
        vertices[j - 1].z += depth * 0.75f;
        vertices[j + 9].z += depth * 0.75f;
        vertices[j - 9].z += depth * 0.75f;
        vertices[j + 10].z += depth * 0.5f;
        vertices[j - 8].z += depth * 0.5f;
        vertices[j + 8].z += depth * 0.5f;
        vertices[j - 10].z += depth * 0.5f;
        vertices[k].z += depth;
        vertices[k + 1].z += depth * 0.75f;
        vertices[k - 1].z += depth * 0.75f;
        vertices[k + 9].z += depth * 0.75f;
        vertices[k - 9].z += depth * 0.75f;
        vertices[k + 10].z += depth * 0.5f;
        vertices[k - 8].z += depth * 0.5f;
        vertices[k + 8].z += depth * 0.5f;
        vertices[k - 10].z += depth * 0.5f;
    }
    for (i = 0; i < 13; i++) {
        if (i <= row - 1) {
            int j = i * 9 + column;
            int k = j + 117;
            RwV3d *far = &vertices[k];
            int m = (i + 13) * 9 + column;   /* k's cell, worked out again (verified: a register of its own) */

            vertices[j].y -= depth / 10.0f;
            far->y -= depth / 10.0f;
            vertices[j - 1].y -= depth / 15.0f;
            vertices[m - 1].y -= depth / 15.0f;
            vertices[j + 1].y -= depth / 15.0f;
            vertices[m + 1].y -= depth / 15.0f;
        } else if (i >= row + 1) {
            int j = i * 9 + column;
            int k = j + 117;

            vertices[j].y += depth / 10.0f;
            vertices[k].y += depth / 10.0f;
            vertices[j - 1].y += depth / 15.0f;
            vertices[k - 1].y += depth / 15.0f;
            vertices[j + 1].y += depth / 15.0f;
            vertices[k + 1].y += depth / 15.0f;
        }
    }
    for (i = 0; i < 9; i++) {
        if (i <= column - 1) {
            int j = row * 9 + i;
            int k = j + 117;

            vertices[j].x -= depth / 10.0f;
            vertices[k].x -= depth / 10.0f;
            vertices[j - 9].x -= depth / 15.0f;
            vertices[k - 9].x -= depth / 15.0f;
            vertices[j + 9].x -= depth / 15.0f;
            vertices[k + 9].x -= depth / 15.0f;
        } else if (i >= row + 1) {
            int j = row * 9 + i;
            int k = j + 117;

            vertices[j].x += depth / 10.0f;
            vertices[k].x += depth / 10.0f;
            vertices[j - 9].x += depth / 15.0f;
            vertices[k - 9].x += depth / 15.0f;
            vertices[j + 9].x += depth / 15.0f;
            vertices[k + 9].x += depth / 15.0f;
        }
    }
    memset(normals, 0, vertex_count * sizeof(RwV3d));
    for (n = 0; n < triangle_count; n++) {
        int a = triangles[n][0];
        int b = triangles[n][1];
        int c = triangles[n][2];
        float x1 = vertices[b].x - vertices[a].x;
        float y1 = vertices[b].y - vertices[a].y;
        float z1 = (vertices[b].z - vertices[a].z) * 3.0f;
        float x2 = vertices[c].x - vertices[a].x;
        float y2 = vertices[c].y - vertices[a].y;
        float z2 = (vertices[c].z - vertices[a].z) * 3.0f;

        normal.x = y1 * z2 - y2 * z1;
        normal.y = z1 * x2 - z2 * x1;
        normal.z = x1 * y2 - x2 * y1;
        if (a >= 117) {
            normals[a].x += normal.x;
            normals[a].y += normal.y;
            normals[a].z += normal.z;
            normals[b].x += normal.x;
            normals[b].y += normal.y;
            normals[b].z += normal.z;
            normals[c].x += normal.x;
            normals[c].y += normal.y;
            normals[c].z += normal.z;
        } else {
            normals[a].x -= normal.x;
            normals[a].y -= normal.y;
            normals[a].z -= normal.z;
            normals[b].x -= normal.x;
            normals[b].y -= normal.y;
            normals[b].z -= normal.z;
            normals[c].x -= normal.x;
            normals[c].y -= normal.y;
            normals[c].z -= normal.z;
        }
    }
    for (n = 0; n < vertex_count; n++) {
        normal.x = normals[n].x;
        normal.y = normals[n].y;
        normal.z = normals[n].z;
        unit_vector(&normal);
        normals[n].x = normal.x;
        normals[n].y = normal.y;
        normals[n].z = normal.z;
    }
    rw_frame_get_root_dirty_flags(*(void **)((char *)model_find_geometry(actor->anim->clump) + 4));
    RpGeometryUnlock(geometry);
}
