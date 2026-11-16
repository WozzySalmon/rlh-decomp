/* broken_door_dent 0x1e7a80: UNCHECKED (match_check.py: NO MATCH, 476 words differ, ours 530 words, original 504;
 * the same algorithm, but GCC's loop strength reduction and register allocation differ: the original walks face-0
 * vertices by pointer and face-1 ones by an index it multiplies by 12 in each branch, spills one more value, and
 * unrolls the 3 x 3 z adjustments with all addresses computed first; the dent loops and the normals loops are laid
 * out like the original's).
 * Dents the broken door's mesh (verified: disassembly; roles inferred). The mesh is two faces of 117 vertices
 * (a grid 9 wide, 13 high; the second face 117 vertices on). Picks a column (2..5) and a row (2..9) that differ from
 * the last ones used, locks the geometry (flags 6) and pushes the z of the 3 x 3 vertices around that cell by
 * depth (centre), 3/4 depth (the four neighbours) and 1/2 depth (the diagonals), on both faces. It then shifts
 * the y of the other vertices of the cell's columns' rows by depth/10 (the cell's column) and depth/15 (the
 * columns either side), down above the cell's row and up below it, and the x of the columns by the same amounts
 * along the row (the "after the cell" test compares the column index with row + 1: as the original does). Then the
 * normals are rebuilt as iris_door_deform does, but with the z edge components times 3 and the first face's
 * normals subtracted, the second's added; each is normalised on VU0. */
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

#define VERT(face, row, col) vertices[(face) * DOOR_FACE + (row) * DOOR_COLUMNS + (col)]

void broken_door_dent(Actor *actor, float depth)
{
    int col, row, r, c, i, j, k, idx0, idx1;
    void *geometry;
    int vertex_count, triangle_count;
    RwV3d *vertices, *normals;
    RwV3d (*grid)[DOOR_COLUMNS];
    unsigned short (*triangles)[4];
    float d10, d15, d34, d12;
    RwV3d n __attribute__((aligned(16)));   /* the face normal, then the vector being normalised */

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
    grid = (RwV3d (*)[DOOR_COLUMNS])vertices;

    idx0 = row * DOOR_COLUMNS + col;
    idx1 = idx0 + DOOR_FACE;
    d34 = depth * 0.75f;
    d12 = depth * 0.5f;
    vertices[idx0].z += depth;
    vertices[idx0 + 1].z += d34;
    vertices[idx0 - 1].z += d34;
    vertices[idx0 + 9].z += d34;
    vertices[idx0 - 9].z += d34;
    vertices[idx0 + 10].z += d12;
    vertices[idx0 - 8].z += d12;
    vertices[idx0 + 8].z += d12;
    vertices[idx0 - 10].z += d12;
    vertices[idx1].z += depth;
    vertices[idx1 + 1].z += d34;
    vertices[idx1 - 1].z += d34;
    vertices[idx1 + 9].z += d34;
    vertices[idx1 - 9].z += d34;
    vertices[idx1 + 10].z += d12;
    vertices[idx1 - 8].z += d12;
    vertices[idx1 + 8].z += d12;
    vertices[idx1 - 10].z += d12;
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
            vertices[k].y += d10;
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
            vertices[k].x += d10;
            grid[row - 1][c].x += d15;
            vertices[k - DOOR_COLUMNS].x += d15;
            grid[row + 1][c].x += d15;
            vertices[k + DOOR_COLUMNS].x += d15;
        }
    }
    memset(normals, 0, vertex_count * sizeof(RwV3d));
    for (i = 0; i < triangle_count; i++) {
        RwV3d *a = &vertices[triangles[i][0]];
        RwV3d *b = &vertices[triangles[i][1]];
        RwV3d *cc = &vertices[triangles[i][2]];
        float e1x = b->x - a->x, e1y = b->y - a->y, e1z = (b->z - a->z) * 3.0f;
        float e2x = cc->x - a->x, e2y = cc->y - a->y, e2z = (cc->z - a->z) * 3.0f;

        n.x = e1y * e2z - e2y * e1z;
        n.y = e1z * e2x - e2z * e1x;
        n.z = e1x * e2y - e2x * e1y;
        if (triangles[i][0] < DOOR_FACE) {
            normals[triangles[i][0]].x -= n.x;
            normals[triangles[i][0]].y -= n.y;
            normals[triangles[i][0]].z -= n.z;
            normals[triangles[i][1]].x -= n.x;
            normals[triangles[i][1]].y -= n.y;
            normals[triangles[i][1]].z -= n.z;
            normals[triangles[i][2]].x -= n.x;
            normals[triangles[i][2]].y -= n.y;
            normals[triangles[i][2]].z -= n.z;
        } else {
            normals[triangles[i][0]].x += n.x;
            normals[triangles[i][0]].y += n.y;
            normals[triangles[i][0]].z += n.z;
            normals[triangles[i][1]].x += n.x;
            normals[triangles[i][1]].y += n.y;
            normals[triangles[i][1]].z += n.z;
            normals[triangles[i][2]].x += n.x;
            normals[triangles[i][2]].y += n.y;
            normals[triangles[i][2]].z += n.z;
        }
    }
    for (i = 0; i < vertex_count; i++) {
        n.x = normals[i].x;
        n.y = normals[i].y;
        n.z = normals[i].z;
        unit_vector(&n);
        normals[i].x = n.x;
        normals[i].y = n.y;
        normals[i].z = n.z;
    }
    rw_frame_get_root_dirty_flags(*(void **)((char *)model_find_geometry(actor->anim->clump) + 4));
    RpGeometryUnlock(geometry);
}
