/* broken_door_dent 0x1e7a80: UNCHECKED (match_check.py: NO MATCH, 411 words differ, ours 504 words, original 504;
 * the dent block's saved pair and temp rotation (the original's s7/s8 against ours, v0/v1/a0), and 2 words of
 * length in the x loop's face-2 vertex address; 2026-11-20: its register pin dropped by the owner's rule of
 * 2026-11-19 (313 words off with them)).
 * Dents the broken door's mesh (verified: disassembly; roles inferred). The mesh is two faces of 117 vertices
 * (a grid 9 wide, 13 high; the second face 117 vertices on). Picks a column (2..5) and a row (2..9) that differ from
 * the last ones used, locks the geometry (flags 6) and pushes the z of the 3 x 3 vertices around that cell by
 * depth (centre), 3/4 depth (the four neighbours) and 1/2 depth (the diagonals), on both faces. It then shifts
 * the y of the other vertices of the cell's columns' rows by depth/10 (the cell's column) and depth/15 (the
 * columns either side), down above the cell's row and up below it, and the x of the columns by the same amounts
 * along the row (the "after the cell" test compares the column index with row + 1: as the original does). Then the
 * normals are rebuilt as iris_door_deform does, but with the z edge components times 3 and the first face's
 * normals subtracted, the second's added; each is normalised on VU0. The second face's stores reach their
 * vertices two ways, as the original does: through the index k (the y loop and the x loop's -= arm) and through
 * its own grid alias grid2 (the x loop's += arm), the same element.
 * 2026-11-21: with the address of `actor` taken (no instruction) it is 302 words off: this compiler makes no tail
 * call in a function with an address-taken local or parameter; the plain form is not found yet. */
#include "broken_door.h"
#include "model.h"
#include "camera_actor.h"
#include "renderware.h"
#include "system.h"

#define DOOR_COLUMNS 9
#define DOOR_ROWS 13
#define DOOR_FACE (DOOR_COLUMNS * DOOR_ROWS)   /* 117 vertices per face (verified) */

OWN(0x41093c, int broken_door_last_column);   /* the column of the last dent, so the next differs (verified use) */
OWN(0x410940, int broken_door_last_row);      /* the row of the last dent (verified use) */

/* The unit vector of *v on VU0 (as camera_vu0_normalize, but in place: v must be 16-byte aligned with 16 bytes of room). */
static inline void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(v) : "memory");
}

#define VERT(face, row, col) vtx[(face) * DOOR_FACE + (row) * DOOR_COLUMNS + (col)]

void broken_door_dent(Actor *actor, float depth)
{
    int col, row, r, c, i, j, k, idx0, idx1, stride;
    void *geometry;
    int vertex_count, triangle_count;
    RwV3d *vertices, *normals;
    RwV3d (*grid)[DOOR_COLUMNS];
    RwV3d (*grid2)[DOOR_COLUMNS];
    unsigned short (*triangles)[4];
    float d10, d15, d34, d12;
    RwV3d n __attribute__((aligned(16)));   /* the face normal, then the vector being normalised */
    AnimState *anim;                        /* held from before the triangle loop to the tail call */

    do {
        col = rand_int_range(2, 6);
    } while (col == broken_door_last_column);
    broken_door_last_column = col;
    do {
        row = rand_int_range(2, 10);
    } while (row == broken_door_last_row);
    broken_door_last_row = row;
    model_mesh_arrays(actor->anim->clump, &geometry, &vertex_count, (void **)&vertices, (void **)&normals,
                      &triangle_count, (void **)&triangles, 0, 0, 1);
    RpGeometryLock(geometry, 6);
    {
    /* nudge: $22 (s2) keeps one dent-loop base register, as the original's s7, so the y arms reload that base
       from its slot (80(sp)) instead of holding a second copy; the pin spans two call-free loops */
    RwV3d *vtx;
    vtx = vertices;
    grid = (RwV3d (*)[DOOR_COLUMNS])vtx;
    /* the second face as the same 9x13 grid, 117 vertices on: grid2[r][c] is vertices[r * 9 + c + DOOR_FACE],
       the element k below (verified: DOOR_FACE is 117 and every index stays under 234) */
    grid2 = (RwV3d (*)[DOOR_COLUMNS])(vertices + DOOR_FACE);

    idx0 = row * DOOR_COLUMNS + col;
    /* the vertex stride as a value: the original computes the second face's row step at run time
       (12 << 3 + 12), so the one address below scales through this variable (verified: sizeof(RwV3d) is 12) */
    stride = sizeof(RwV3d);
    idx1 = idx0 + DOOR_FACE;
    d34 = depth * 0.75f;
    d12 = depth * 0.5f;
    vtx[idx0].z += depth;
    vtx[idx0 + 1].z += d34;
    vtx[idx0 - 1].z += d34;
    vtx[idx0 + 9].z += d34;
    vtx[idx0 - 9].z += d34;
    vtx[idx0 + 10].z += d12;
    vtx[idx0 - 8].z += d12;
    vtx[idx0 + 8].z += d12;
    vtx[idx0 - 10].z += d12;
    vtx[idx1].z += depth;
    vtx[idx1 + 1].z += d34;
    vtx[idx1 - 1].z += d34;
    vtx[idx1 + 9].z += d34;
    vtx[idx1 - 9].z += d34;
    vtx[idx1 + 10].z += d12;
    vtx[idx1 - 8].z += d12;
    vtx[idx1 + 8].z += d12;
    vtx[idx1 - 10].z += d12;
    for (r = 0; r < DOOR_ROWS; r++) {
        j = r * DOOR_COLUMNS + col;
        k = j + DOOR_FACE;
        if (r <= row - 1) {
            d10 = depth / 10.0f;
            d15 = depth / 15.0f;
            grid[r][col].y -= d10;
            vertices[k].y -= d10;
            grid[r][col - 1].y -= d15;
            vertices[k - 1].y -= d15;
            grid[r][col + 1].y -= d15;
            vertices[k + 1].y -= d15;
        } else if (r >= row + 1) {
            d10 = depth / 10.0f;
            d15 = depth / 15.0f;
            grid[r][col].y += d10;
            /* the same vertex as vertices[k] (stride is its size), reached through the run-time stride */
            ((RwV3d *)((char *)vertices + k * stride))->y += d10;
            grid[r][col - 1].y += d15;
            vertices[k - 1].y += d15;
            grid[r][col + 1].y += d15;
            vertices[k + 1].y += d15;
        }
    }
    for (c = 0; c < DOOR_COLUMNS; c++) {
        j = row * DOOR_COLUMNS + c;
        k = j + DOOR_FACE;
        if (c <= col - 1) {
            d10 = depth / 10.0f;
            d15 = depth / 15.0f;
            grid[row][c].x -= d10;
            vertices[k].x -= d10;
            grid[row - 1][c].x -= d15;
            vertices[k - DOOR_COLUMNS].x -= d15;
            grid[row + 1][c].x -= d15;
            vertices[k + DOOR_COLUMNS].x -= d15;
        } else if (c >= row + 1) {
            d10 = depth / 10.0f;
            d15 = depth / 15.0f;
            grid[row][c].x += d10;
            grid2[row][c].x += d10;
            grid[row - 1][c].x += d15;
            grid2[row - 1][c].x += d15;
            grid[row + 1][c].x += d15;
            grid2[row + 1][c].x += d15;
        }
    }
    }
    memset(normals, 0, vertex_count * sizeof(RwV3d));
    for (i = 0; i < triangle_count; i++) {
        int i0 = triangles[i][0];
        int i1 = triangles[i][1];
        int i2 = triangles[i][2];
        float e1x = vertices[i1].x - vertices[i0].x;
        float e1y = vertices[i1].y - vertices[i0].y;
        float e1z = (vertices[i1].z - vertices[i0].z) * 3.0f;
        float e2x = vertices[i2].x - vertices[i0].x;
        float e2y = vertices[i2].y - vertices[i0].y;
        float e2z = (vertices[i2].z - vertices[i0].z) * 3.0f;

        n.x = e1y * e2z - e2y * e1z;
        n.y = e1z * e2x - e2z * e1x;
        n.z = e1x * e2y - e2x * e1y;
        if (DOOR_FACE <= i0) {
            normals[i0].x += n.x;
            normals[i0].y += n.y;
            normals[i0].z += n.z;
            normals[i1].x += n.x;
            normals[i1].y += n.y;
            normals[i1].z += n.z;
            normals[i2].x += n.x;
            normals[i2].y += n.y;
            normals[i2].z += n.z;
        } else {
            normals[i0].x -= n.x;
            normals[i0].y -= n.y;
            normals[i0].z -= n.z;
            normals[i1].x -= n.x;
            normals[i1].y -= n.y;
            normals[i1].z -= n.z;
            normals[i2].x -= n.x;
            normals[i2].y -= n.y;
            normals[i2].z -= n.z;
        }
    }
    anim = actor->anim;   /* read after the triangle loop, as the original's load at the normalize loop's entry */
    {
        RwV3d *v = normals;
        int count = vertex_count;

        for (i = 0; i < count; i++) {
            n.x = v[i].x;
            n.y = v[i].y;
            n.z = v[i].z;
            unit_vector(&n);
            v[i].x = n.x;
            v[i].y = n.y;
            v[i].z = n.z;
        }
    }
    rw_frame_get_root_dirty_flags(*(void **)((char *)model_find_geometry(anim->clump) + 4));
    RpGeometryUnlock(geometry);
}
