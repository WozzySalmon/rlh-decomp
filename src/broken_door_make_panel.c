/* broken_door_make_panel 0x1e6f88: UNCHECKED (match_check.py: NO MATCH, 264 words differ, ours 698 words, original
 * 702; written plainly as C; as C++ the same code is 14 words off (research/lead/nearstart/), since the first loops'
 * point and the panel's colour share a stack slot there).
 * Breaks a door: builds the loose panel from the door actor's model and gives it to the broken-door actor, then deletes
 * the door actor (verified: disassembly; roles inferred). The model's vertices are taken to world space; of those on
 * the top or bottom plane of its bounding box (within 0.01) whose world normal points along z (|nz| >= 0.707), the
 * one nearest each of the box's 8 corners is kept (corner k: x max when bit 2 is set, y max for bit 1, z max for
 * bit 0). A new 9 x 13 vertex grid, two faces of 117 vertices (234), 192 quads (384 triangles, 1152 indices) is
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

/* a vertex of the new mesh: 16 bytes, the last word unused (verified) */
typedef struct PanelPosition { float x, y, z, pad; } PanelPosition;
typedef struct PanelUv { float u, v; } PanelUv;

/* o = v, one component after another (a macro or inline of the original's) */
static __inline__ void copy_vec3(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

void broken_door_make_panel(Actor *actor, Actor *door)
{
    int nearest[8];
    float best[8] = { 1e37f, 1e37f, 1e37f, 1e37f, 1e37f, 1e37f, 1e37f, 1e37f };
    void *geometry;
    int vertex_count;
    RwV3d *vertices;
    RwV3d *normals;
    int triangle_count;
    unsigned short (*triangles)[4];
    PanelUv *uvs;
    RwMatrix *matrix;
    float minx, miny, minz, maxx, maxy, maxz;
    int i, j;

    model_mesh_arrays(door->anim->clump, &geometry, &vertex_count, (void **)&vertices, (void **)&normals,
                      &triangle_count, (void **)&triangles, (void **)&uvs, (void **)&matrix, 1);
    minz = minx = miny = 1e37f;
    maxz = maxx = maxy = -1e37f;
    for (i = 0; i < vertex_count; i++) {
        RwV3d p;

        RwV3dTransformPoints(&p, &vertices[i], 1, matrix);
        if (p.x < minx)
            minx = p.x;
        if (p.y < miny)
            miny = p.y;
        if (p.z < minz)
            minz = p.z;
        if (p.x > maxx)
            maxx = p.x;
        if (p.y > maxy)
            maxy = p.y;
        if (p.z > maxz)
            maxz = p.z;
    }
    for (i = 0; i < vertex_count; i++) {
        RwV3d p;
        RwV3d n;
        float d;

        RwV3dTransformPoints(&p, &vertices[i], 1, matrix);
        RwV3dTransformVectors(&n, &normals[i], 1, matrix);
        if (__builtin_fabsf(p.y - miny) > 0.01f && __builtin_fabsf(p.y - maxy) > 0.01f)
            continue;
        if (n.z > -0.707f && n.z < 0.707f)
            continue;
        d = (p.x - minx) * (p.x - minx) + (p.y - miny) * (p.y - miny) + (p.z - minz) * (p.z - minz);
        if (d < best[0]) {
            best[0] = d;
            nearest[0] = i;
        }
        d = (p.x - minx) * (p.x - minx) + (p.y - miny) * (p.y - miny) + (p.z - maxz) * (p.z - maxz);
        if (d < best[1]) {
            best[1] = d;
            nearest[1] = i;
        }
        d = (p.x - minx) * (p.x - minx) + (p.y - maxy) * (p.y - maxy) + (p.z - minz) * (p.z - minz);
        if (d < best[2]) {
            best[2] = d;
            nearest[2] = i;
        }
        d = (p.x - minx) * (p.x - minx) + (p.y - maxy) * (p.y - maxy) + (p.z - maxz) * (p.z - maxz);
        if (d < best[3]) {
            best[3] = d;
            nearest[3] = i;
        }
        d = (p.x - maxx) * (p.x - maxx) + (p.y - miny) * (p.y - miny) + (p.z - minz) * (p.z - minz);
        if (d < best[4]) {
            best[4] = d;
            nearest[4] = i;
        }
        d = (p.x - maxx) * (p.x - maxx) + (p.y - miny) * (p.y - miny) + (p.z - maxz) * (p.z - maxz);
        if (d < best[5]) {
            best[5] = d;
            nearest[5] = i;
        }
        d = (p.x - maxx) * (p.x - maxx) + (p.y - maxy) * (p.y - maxy) + (p.z - minz) * (p.z - minz);
        if (d < best[6]) {
            best[6] = d;
            nearest[6] = i;
        }
        d = (p.x - maxx) * (p.x - maxx) + (p.y - maxy) * (p.y - maxy) + (p.z - maxz) * (p.z - maxz);
        if (d < best[7]) {
            best[7] = d;
            nearest[7] = i;
        }
    }
    {
        int face_total = 117;
        int vertex_total = face_total * 2;
        int index_total = 1152;
        PanelUv *new_uvs;
        short *indices = (short *)mem_alloc_tracked(index_total * sizeof(short));
        PanelPosition *positions = (PanelPosition *)mem_alloc_tracked(vertex_total * sizeof(PanelPosition));
        new_uvs = (PanelUv *)mem_alloc_tracked(vertex_total * sizeof(PanelUv));
        {
            MeshColour colour = { { 255, 255, 255, 255 } };
            RwV3d corner[8];
            float x, y, u0, v0, u1, v1;   /* the running position and texture coordinates of the two faces */
            float first_x, first_y, first_v0, first_v1, first_u0, first_u1, near_z, far_z;
            float step_x, step_y, step_u0, step_u1, step_v0, step_v1;
            float umin, umax;
            int count;
            int row;
            void *clump;
            void *new_geometry;
            RwV3d *new_vertices;
            RwV3d *new_normals;
            RwV3d normal0;
            RwV3d normal1;
            RwV3d position;
            RwV3d *from;
            BrokenDoorData *data;
            RwMatrix m;

            for (i = 0; i < 8; i++)
                RwV3dTransformPoints(&corner[i], &vertices[nearest[i]], 1, matrix);
            first_y = corner[0].y;
            near_z = corner[0].z;
            first_v0 = uvs[nearest[0]].v;
            first_u0 = uvs[nearest[0]].u;
            step_u0 = (uvs[nearest[6]].u - first_u0) / 8.0f;
            step_v0 = (uvs[nearest[6]].v - first_v0) / 12.0f;
            first_x = corner[0].x;
            step_y = (corner[6].y - first_y) / 12.0f;
            step_x = (corner[6].x - first_x) / 8.0f;
            first_v1 = uvs[nearest[1]].v;
            first_u1 = uvs[nearest[1]].u;
            count = 0;
            step_u1 = (uvs[nearest[7]].u - first_u1) / 8.0f;
            step_v1 = (uvs[nearest[7]].v - first_v1) / 12.0f;
            umin = 100.0f;
            umax = -100.0f;
            far_z = corner[1].z;
            for (i = 0; i < face_total; i++) {
                if (uvs[i].u < umin)
                    umin = uvs[i].u;
                if (uvs[i].u > umax)
                    umax = uvs[i].u;
            }
            y = first_y;
            v0 = first_v0;
            v1 = first_v1;
            for (row = 0; row < 13; row++) {
                for (i = 0, x = first_x, u0 = first_u0, u1 = first_u1; i < 9; i++) {
                    int k = i + row * 9;

                    positions[k].x = x;
                    positions[k].y = y;
                    positions[k].z = near_z;
                    new_uvs[k].u = u0;
                    new_uvs[k].v = v0;
                    k += face_total;
                    positions[k].x = x;
                    positions[k].y = y;
                    positions[k].z = far_z;
                    new_uvs[k].u = u1;
                    new_uvs[k].v = v1;
                    x += step_x;
                    u0 += step_u0;
                    u1 += step_u1;
                }
                y += step_y;
                v0 += step_v0;
                v1 += step_v1;
            }
            for (row = 0; row < 12; row++) {
                for (i = 0; i < 8; i++) {
                    int k = i + row * 9;

                    indices[count++] = k;
                    indices[count++] = k + 1;
                    indices[count++] = k + 10;
                    indices[count++] = k;
                    indices[count++] = k + 10;
                    indices[count++] = k + 9;
                }
            }
            count = index_total / 2;
            for (row = 0; row < 12; row++) {
                for (i = 0; i < 8; i++) {
                    int k = row * 9 + i + face_total;

                    indices[count++] = k;
                    indices[count++] = k + 1;
                    indices[count++] = k + 10;
                    indices[count++] = k;
                    indices[count++] = k + 10;
                    indices[count++] = k + 9;
                }
            }
            mem_layer_push(9, 0);
            clump = model_create_mesh_clump(234, (float *)positions, index_total / 3, indices, (float *)new_uvs, 0, colour, 0, (int)door->anim->clump);
            mem_layer_pop(9);
            model_mesh_arrays(clump, &new_geometry, 0, (void **)&new_vertices, (void **)&new_normals, 0, 0, 0, 0, 1);
            RwV3dTransformVectors(&normal0, &normals[nearest[0]], 1, matrix);
            RwV3dTransformVectors(&normal1, &normals[nearest[1]], 1, matrix);
            actor_build_model_instance(actor, clump);
            RpGeometryLock(new_geometry, 6);
            ((Body *)actor->body)->centre.x = 0;
            for (i = 0; i < 117; i++) {
                int j = i + 117;

                new_normals[i] = normal0;
                new_normals[j] = normal1;
            }
            rw_frame_get_root_dirty_flags(*(void **)((char *)model_find_geometry(clump) + 4));
            RpGeometryUnlock(new_geometry);
            from = door->attach ? (RwV3d *)actor_target_position(door->attach) : &door->pos;
            copy_vec3(&position, from);
            data = BROKEN_DOOR_DATA(actor);
            data->section = world_section_at_fn(&position, -1);
            matrix_copy(&m, door->attach ? (RwMatrix *)path_point_position(door->attach) : (RwMatrix *)&door->right);
            copy_vec3(&actor->right, &m.right);
            ((Body *)actor->body)->pre_cb = collision_box_walls;
            copy_vec3(&actor->up, &m.up);
            copy_vec3(&actor->forward, &m.at);
            if (indices)
                mem_free_tracked(indices);
            if (positions)
                mem_free_tracked(positions);
            if (new_uvs)
                mem_free_tracked(new_uvs);
            actor_delete(door);
        }
    }
}
