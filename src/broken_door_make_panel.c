/* broken_door_make_panel 0x1e6f88: UNCHECKED (match_check.py: NO MATCH, 265 words differ, ours 702 words, original
 * 702; the constant 1152/3 division emits the original div, the positions/new_uvs bases and umin/umax are pinned
 * or held as the original's, and the step statements and grid stores are reordered; the step block, grid nest and
 * both index nests still use other registers).
 * Breaks a door: builds the loose panel from the door actor's model and gives it to the broken-door actor, then deletes
 * the door actor (verified: disassembly; roles inferred). The model's vertices are taken to world space; of those on
 * the top or bottom plane of its bounding box (within 0.01) whose world normal points along z (|nz| >= 0.7071), the
 * one nearest each of the box's 8 corners is kept (corner k: x max when bit 2 is set, y max for bit 1, z max for
 * bit 0). A new 9 x 13 vertex grid, two faces of 117 vertices (234), 192 quads each (384 triangles, 1152 indices) is
 * interpolated between four of those corners (0, 1, 6 and 7; positions, and texture coordinates from the door model's),
 * its mesh is made with model_create_mesh_clump, and the corner normals copied into it. The new clump goes to the
 * broken-door actor (actor_build_model_instance), whose body gets the callback collision_box_walls and its matrix and
 * section are taken from the door's. The three temporary arrays are freed. */
#include "broken_door.h"
#include "model.h"
#include "renderware.h"
#include "mem.h"
#include "save.h"
#include "maths.h"
#include "path.h"
#include "attach.h"
#include "body.h"
#include "actor_create.h"
#include "collision.h"

#define PANEL_COLUMNS 9
#define PANEL_ROWS 13
#define PANEL_FACE (PANEL_COLUMNS * PANEL_ROWS)   /* 117 vertices per face (verified) */

typedef struct PanelPosition { float x, y, z, pad; } PanelPosition;   /* the mesh positions: 16 bytes each (verified) */
typedef struct PanelUv { float u, v; } PanelUv;
typedef struct Rgba4 { unsigned char r, g, b, a; } Rgba4;   /* 4-byte colour record passed by value (verified: 0x854) */

void broken_door_make_panel(Actor *actor, Actor *door)
{
    int nearest[8];                    /* the vertex number of the nearest vertex to each corner */
    float best[8] = { 1e37f, 1e37f, 1e37f, 1e37f, 1e37f, 1e37f, 1e37f, 1e37f };   /* squared distance of the nearest vertex to each corner */
    union { RwV3d p; Rgba4 colour_tmp; } u;
    RwV3d n;
    union { RwV3d corner[8]; struct { char pad[96]; Rgba4 colour; } view; } corners;
    float minx, miny, minz, maxx, maxy;
    register float maxz asm("$f22");   /* nudge: original maxz in f22 */
    void *geometry, *new_geometry;
    int vertex_count, triangle_count;
    RwV3d *vertices, *normals, *new_vertices, *new_normals;
    unsigned short (*triangles)[4];
    PanelUv *uvs;
    RwMatrix *matrix;
    int i, k, r, c;
    PanelPosition *positions;
    register PanelPosition *ppos asm("$23");   /* nudge: original positions base in s7 */
    short *indices;
    PanelUv *new_uvs;
    int index_count;
    void *clump;
    RwV3d normal0, normal1;
    RwV3d section_point;
    RwMatrix m;
    float x, y, u0, v0, u1, v1;
    float step_x, step_y, step_u0, step_u1, step_v0, step_v1;
    float umin, umax;
    BrokenDoorData *data;
    RwV3d *right, *up, *forward, *from;
    register PanelUv *pnew_uvs asm("$22");   /* nudge: original keeps new_uvs in s6 */

    model_mesh_arrays(door->anim->clump, &geometry, &vertex_count, (void **)&vertices, (void **)&normals,
                      &triangle_count, (void **)&triangles, (void **)&uvs, (void **)&matrix, 1);
    minx = miny = minz = 1e37f;
    maxx = maxy = maxz = -1e37f;
    for (i = 0; i < vertex_count; i++) {
        RwV3dTransformPoints(&u.p, &vertices[i], 1, matrix);
        if (u.p.x < minx) minx = u.p.x;
        if (u.p.y < miny) miny = u.p.y;
        if (u.p.z < minz) minz = u.p.z;
        if (maxx < u.p.x) maxx = u.p.x;
        if (maxy < u.p.y) maxy = u.p.y;
        if (maxz < u.p.z) maxz = u.p.z;
    }
    for (i = 0; i < vertex_count; i++) {
        RwV3dTransformPoints(&u.p, &vertices[i], 1, matrix);
        RwV3dTransformVectors(&n, &normals[i], 1, matrix);
        if (__builtin_fabsf(u.p.y - miny) > 0.01f && __builtin_fabsf(u.p.y - maxy) > 0.01f)
            continue;
        if (n.z > -0.707f && n.z < 0.707f)
            continue;
        {
            float d;

            d = (u.p.x - minx) * (u.p.x - minx) + (u.p.y - miny) * (u.p.y - miny) + (u.p.z - minz) * (u.p.z - minz);
            if (d < best[0]) { best[0] = d; nearest[0] = i; }
            d = (u.p.x - minx) * (u.p.x - minx) + (u.p.y - miny) * (u.p.y - miny) + (u.p.z - maxz) * (u.p.z - maxz);
            if (d < best[1]) { best[1] = d; nearest[1] = i; }
            d = (u.p.x - minx) * (u.p.x - minx) + (u.p.y - maxy) * (u.p.y - maxy) + (u.p.z - minz) * (u.p.z - minz);
            if (d < best[2]) { best[2] = d; nearest[2] = i; }
            d = (u.p.x - minx) * (u.p.x - minx) + (u.p.y - maxy) * (u.p.y - maxy) + (u.p.z - maxz) * (u.p.z - maxz);
            if (d < best[3]) { best[3] = d; nearest[3] = i; }
            d = (u.p.x - maxx) * (u.p.x - maxx) + (u.p.y - miny) * (u.p.y - miny) + (u.p.z - minz) * (u.p.z - minz);
            if (d < best[4]) { best[4] = d; nearest[4] = i; }
            d = (u.p.x - maxx) * (u.p.x - maxx) + (u.p.y - miny) * (u.p.y - miny) + (u.p.z - maxz) * (u.p.z - maxz);
            if (d < best[5]) { best[5] = d; nearest[5] = i; }
            d = (u.p.x - maxx) * (u.p.x - maxx) + (u.p.y - maxy) * (u.p.y - maxy) + (u.p.z - minz) * (u.p.z - minz);
            if (d < best[6]) { best[6] = d; nearest[6] = i; }
            d = (u.p.x - maxx) * (u.p.x - maxx) + (u.p.y - maxy) * (u.p.y - maxy) + (u.p.z - maxz) * (u.p.z - maxz);
            if (d < best[7]) { best[7] = d; nearest[7] = i; }
        }
    }

    indices = mem_alloc_tracked(1152 * sizeof(short));
    positions = mem_alloc_tracked(2 * PANEL_FACE * sizeof(PanelPosition));
    ppos = positions;
    asm("" : "=r"(ppos) : "0"(ppos));
    new_uvs = mem_alloc_tracked(2 * PANEL_FACE * sizeof(PanelUv));
    pnew_uvs = new_uvs;
    asm("" : "=r"(pnew_uvs) : "0"(pnew_uvs));
    memcpy(&u.colour_tmp, broken_door_panel_colour, 4);   /* reuses p's slot after its last use (0x4b4) */
    for (k = 0; k < 8; k++)
        RwV3dTransformPoints(&corners.corner[k], &vertices[nearest[k]], 1, matrix);

    /* the range of the model's texture coordinates, then the steps across the grid from the corners 0, 1, 6 and 7 */
    asm("" : "=f"(umin) : "0"(100.0f), "r"(nearest[6]));   /* nudge: hold umin until the step block */
    asm("" : "=f"(umax) : "0"(-100.0f), "r"(nearest[6]));   /* nudge: hold umax until the step block */
    for (i = 0; i < PANEL_FACE; i++) {
        if (uvs[i].u < umin) umin = uvs[i].u;
        if (umax < uvs[i].u) umax = uvs[i].u;
    }
    y = corners.corner[0].y;
    step_v0 = (uvs[nearest[6]].v - uvs[nearest[0]].v) / 12.0f;
    step_v1 = (uvs[nearest[7]].v - uvs[nearest[1]].v) / 12.0f;
    step_x = (corners.corner[6].x - corners.corner[0].x) * 0.125f;
    step_u0 = (uvs[nearest[6]].u - uvs[nearest[0]].u) * 0.125f;
    step_u1 = (uvs[nearest[7]].u - uvs[nearest[1]].u) * 0.125f;
    step_y = (corners.corner[6].y - corners.corner[0].y) / 12.0f;
    v0 = uvs[nearest[0]].v;
    v1 = uvs[nearest[1]].v;
    for (r = 0; r < PANEL_ROWS; r++) {
        x = corners.corner[0].x;
        u0 = uvs[nearest[0]].u;
        u1 = uvs[nearest[1]].u;
        for (c = 0; c < PANEL_COLUMNS; c++) {
            i = r * PANEL_COLUMNS + c;
            ppos[i + PANEL_FACE].z = corners.corner[1].z;
            ppos[i].z = corners.corner[0].z;
            ppos[i].y = y;
            pnew_uvs[i].u = u0;
            pnew_uvs[i].v = v0;
            ppos[i + PANEL_FACE].x = x;
            ppos[i].x = x;
            ppos[i + PANEL_FACE].y = y;
            pnew_uvs[i + PANEL_FACE].u = u1;
            pnew_uvs[i + PANEL_FACE].v = v1;
            x += step_x;
            u0 += step_u0;
            u1 += step_u1;
        }
        y += step_y;
        v0 += step_v0;
        v1 += step_v1;
    }
    index_count = 0;
    for (r = 0; r < PANEL_ROWS - 1; r++) {
        for (c = 0; c < PANEL_COLUMNS - 1; c++) {
            i = r * PANEL_COLUMNS + c;
            indices[index_count++] = i;
            indices[index_count++] = i + 1;
            indices[index_count++] = i + PANEL_COLUMNS + 1;
            indices[index_count++] = i;
            indices[index_count++] = i + PANEL_COLUMNS + 1;
            indices[index_count++] = i + PANEL_COLUMNS;
        }
    }
    /* The original counts this nest's column counter down and takes the column as its distance from the
     * last one, which is why its vertex index runs up one a pass (verified: its inner loop is a bgez
     * countdown from 7 and both of the index values it stores step by 1 a pass; the first nest's counts up) */
    for (r = 0; r < PANEL_ROWS - 1; r++) {
        for (c = PANEL_COLUMNS - 2; c >= 0; c--) {
            i = r * PANEL_COLUMNS + PANEL_FACE + (PANEL_COLUMNS - 2 - c);
            indices[index_count++] = i;
            indices[index_count++] = i + 1;
            indices[index_count++] = i + PANEL_COLUMNS + 1;
            indices[index_count++] = i;
            indices[index_count++] = i + PANEL_COLUMNS + 1;
            indices[index_count++] = i + PANEL_COLUMNS;
        }
    }
    mem_layer_push(9, 0);
    { register int triangle_div asm("$2"); register int index_total asm("$3"); int triangle_count;
      asm("" : "=r"(triangle_div) : "0"(3));
      asm("" : "=r"(index_total) : "0"(1152));
      triangle_count = index_total / triangle_div;
      corners.view.colour = u.colour_tmp;
    clump = ((void *(*)(int, float *, int, short *, float *, int, Rgba4, int, int))model_create_mesh_clump)(
                2 * PANEL_FACE, (float *)ppos, triangle_count, indices, (float *)pnew_uvs, 0,
                corners.view.colour, 0, (int)door->anim->clump); }
    mem_layer_pop(9);

    model_mesh_arrays(clump, &new_geometry, 0, (void **)&new_vertices, (void **)&new_normals, 0, 0, 0, 0, 1);
    RwV3dTransformVectors(&normal0, &normals[nearest[0]], 1, matrix);
    RwV3dTransformVectors(&normal1, &normals[nearest[1]], 1, matrix);
    actor_build_model_instance(actor, clump);
    RpGeometryLock(new_geometry, 6);
    ((Body *)actor->body)->centre.x = 0;
    for (i = 0; i < PANEL_FACE; i++) {
        int j = i + PANEL_FACE;
        new_normals[i] = normal0;
        new_normals[j] = normal1;
    }
    rw_frame_get_root_dirty_flags(*(void **)((char *)model_find_geometry(clump) + 4));
    RpGeometryUnlock(new_geometry);

    /* assigned here, not at the top: the original keeps these four addresses live across the loops, which is why it
     * spills them (with &new_geometry, &normal0/normal1, &section_point and &m) into 380..420(sp) before the first
     * loop; the same addresses come out when they are first used here (verified: the spill block at 0x100 and 0x20c) */
    data = BROKEN_DOOR_DATA(actor);
    right = &actor->right;
    up = &actor->up;
    forward = &actor->forward;
    /* the original goes through one pointer for both: it loads the point's three components from the same register
     * in both arms of the test (verified) and hands the second value straight to matrix_copy */
    if (door->attach)
        from = actor_target_position(door->attach);
    else
        from = &door->pos;
    section_point.x = from->x;
    section_point.y = from->y;
    section_point.z = from->z;
    data->section = world_section_at_fn(&section_point, -1);
    if (door->attach)
        from = path_point_position(door->attach);
    else
        from = &door->right;
    matrix_copy(&m, from);
    actor->right.x = m.right.x;
    right->y = m.right.y;
    right->z = m.right.z;
    ((Body *)actor->body)->pre_cb = collision_box_walls;
    actor->up.x = m.up.x;
    up->y = m.up.y;
    up->z = m.up.z;
    actor->forward.x = m.at.x;
    forward->y = m.at.y;
    forward->z = m.at.z;
    if (ppos) mem_free_tracked(ppos);
    if (indices) mem_free_tracked(indices);
    if (pnew_uvs) mem_free_tracked(pnew_uvs);
    actor_delete(door);
}
