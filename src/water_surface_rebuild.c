/* water_surface_rebuild 0x1e2a70: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is
 * written plainly over the grid by index, its vectors are shared by the whole function, and the normals go through
 * the same volatile scratch as maths.h's helpers).
 * Rebuilds a water grid model's vertex normals and texture coordinates from the
 * ripple heights. Each triangle adds a face normal to its three vertices (from the heights for a cylinder grid or
 * a type 0x60 water, else from the vertex positions, flipped to face the grid normal); each normal is then
 * normalised and, if the model has texture coordinates, uv mode 1 sets (0.5 x + 0.5, 0.5 y + 0.5) and mode 2 sets
 * (x + scale column / columns, z + scale row / rows) (verified). The eye (the camera's position first, then the
 * water's, relative to the plane's normal for a plane) is only handed to uv mode 1's step, which loads it and does
 * not use it.
 * Counted as forced for its two volatile scratch vectors, but they are probably the original's own (inferred: maths.h's
 * vector helpers have the same, and without either the function is two loads short). Marked so, 2026-12-24. */
#include "water.h"
#include "model.h"

/* the grid being rebuilt */
#define GRID (water_grids + grid)

/* a copy of one of the mesh's points or normals */
static __inline__ void vector_fetch(RwV3d *o, RwV3d *v)
{
    RwV3d t;

    copy_vec3(&t, v);
    copy_vec3(o, &t);
}

/* the normal made a unit vector on VU0, into *normal and *o; the eye and the point are loaded and not used */
static __inline__ void water_unit_normal(RwV3d *eye, RwV3d *point, RwV3d *normal, RwV3d *o)
{
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%0)\n\t"
        "lqc2 $vf2, 0(%1)\n\t"
        "lqc2 $vf3, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf3, $vf3\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf3, $vf3, Q\n\t"
        "sqc2 $vf3, 0(%2)\n\t"
        "sqc2 $vf3, 0(%3)"
        : : "r"(eye), "r"(point), "r"(normal), "r"(o));
}

/* *v made a unit vector on VU0, through *o, which keeps a copy */
static __inline__ void vector_unit_through(RwV3d *o, RwV3d *v)
{
    volatile float *p = (volatile float *)o;

    p[0] = v->x;
    p[1] = v->y;
    p[2] = v->z;
    VU0_NORMALIZE_AT(p);
    v->x = p[0];
    v->y = p[1];
    v->z = p[2];
}

void water_surface_rebuild(int grid_index, void *model)
{
    RwV3d face;
    RwV3d eye;
    RwV3d up;
    RwV3d pa;       /* a triangle's points; the last loop uses pa and pc again */
    RwV3d pb;
    RwV3d pc;
    RpGeometry *geometry;
    RwV3d *points;
    RwV3d *normals;
    RwTexCoords *uvs;
    RpTriangle *triangles;
    WaterData *water;
    int grid;       /* grid_index again: the original keeps it twice (verified: s6) */
    int i;

    grid_index--;
    copy_vec3(&eye, (RwV3d *)&game_camera);
    face.x = 0.0f;
    face.y = 0.0f;
    face.z = 0.0f;
    if ((unsigned int)grid_index >= WATER_GRID_SLOTS)
        return;
    if (!water_grids[grid_index].used)
        return;
    grid = grid_index;
    copy_vec3(&up, &GRID->normal);
    if (GRID->shape != 1) {
        sub_vec3(&pa, actor_place(GRID->owner), &GRID->normal);
        copy_vec3(&eye, &pa);
    } else {
        copy_vec3(&eye, actor_place(GRID->owner));
    }

    geometry = *(RpGeometry **)((char *)model_first_atomic(model) + 0x18);
    uvs = geometry->texCoords[0];
    triangles = geometry->triangles;
    points = geometry->morphTarget->verts;
    normals = geometry->morphTarget->normals;
    water = WATER_DATA(GRID->owner);
    memset(normals, 0, GRID->vertex_count * sizeof(RwV3d));
    if (GRID->shape != 1 && water->type != 0x60) {
        for (i = 0; i < GRID->triangles; i++) {
            int a = triangles[i].vertex[0];
            int b = triangles[i].vertex[1];
            int c = triangles[i].vertex[2];
            float ab_x;
            float ab_y;
            float ab_z;
            float ac_x;
            float ac_y;
            float ac_z;

            vector_fetch(&pa, &points[a]);
            vector_fetch(&pb, &points[b]);
            vector_fetch(&pc, &points[c]);
            ab_x = pb.x - pa.x;
            ab_y = pb.y - pa.y;
            ab_z = pb.z - pa.z;
            ac_x = pc.x - pa.x;
            ac_y = pc.y - pa.y;
            ac_z = pc.z - pa.z;
            face.x = ab_y * ac_z - ac_y * ab_z;
            face.y = ab_z * ac_x - ac_z * ab_x;
            face.z = ab_x * ac_y - ac_x * ab_y;
            if (face.x * up.x + face.y * up.y + face.z * up.z < 0.0f) {
                face.x = -face.x;
                face.y = -face.y;
                face.z = -face.z;
            }
            inc_vec3(&normals[a], &face);
            inc_vec3(&normals[b], &face);
            inc_vec3(&normals[c], &face);
        }
    } else {
        for (i = 0; i < GRID->triangles; i++) {
            int a = triangles[i].vertex[0];
            int b = triangles[i].vertex[1];
            int c = triangles[i].vertex[2];
            float ab_u = b - a == 1 || b - a > GRID->columns ? 0.05f : 0.0f;
            float ab_v = b - a > 1 ? 0.05f : 0.0f;
            float ab_h = GRID->heights[b] - GRID->heights[a];
            float ac_u = c - a == 1 || c - a > GRID->columns ? 0.05f : 0.0f;
            float ac_v = c - a > 1 ? 0.05f : 0.0f;
            float ac_h = GRID->heights[c] - GRID->heights[a];

            vector_fetch(&pa, &points[a]);
            vector_fetch(&pb, &points[b]);
            vector_fetch(&pc, &points[c]);
            face.x = ab_v * ac_h - ac_v * ab_h;
            face.y = ab_h * ac_u - ac_h * ab_u;
            face.z = ab_u * ac_v - ac_u * ab_v;
            inc_vec3(&normals[a], &face);
            inc_vec3(&normals[b], &face);
            inc_vec3(&normals[c], &face);
        }
    }

    for (i = 0; i < GRID->vertex_count; i++) {
        WaterLayer *layer = GRID->layers;

        if (layer->uv_mode == 1) {
            volatile RwV3d normal;
            RwV3d *point = &points[i];

            copy_vec3(&pc, point);
            normal.x = normals[i].x;
            normal.y = normals[i].y;
            normal.z = normals[i].z;
            water_unit_normal(&eye, &pc, (RwV3d *)&normal, &pa);
            normals[i].x = normal.x;
            normals[i].y = normal.y;
            normals[i].z = normal.z;
            if (uvs) {
                uvs[i].u = pa.x * 0.5f + 0.5f;
                uvs[i].v = pa.y * 0.5f + 0.5f;
            }
        } else if (layer->uv_mode == 2) {
            float u = (float)(i % GRID->columns) / (float)GRID->columns;
            float v = (float)(i / GRID->columns) / (float)GRID->rows;

            vector_unit_through(&pa, &normals[i]);
            if (uvs) {
                uvs[i].u = normals[i].x + layer->uv_scale * u;
                uvs[i].v = normals[i].z + layer->uv_scale * v;
            }
        }
    }
}
