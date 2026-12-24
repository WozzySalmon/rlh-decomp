/* collision_segment_box_entry 0x1a81e8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, built as
 * C++, where blocks share stack slots, since each face goes through one macro with MIN and MAX, its corners are
 * filled face by face, and the last vector update is a macro).
 * Where the segment from..to first meets the sides of the actor's box, as a share
 * of the segment (0 for none), the point written to *hit. The box (body size +0x70..0x78, centred in x and z, base at
 * the body position) is built as four vertical faces in box_corners, turned by the actor's matrix; each face's plane is
 * crossed by the segment either way and the crossing must lie within the face's span on all three axes with 0.05 slack.
 * Top and bottom are never tested (verified). */
#define BUILT_AS_CXX
#include "collision.h"
#include "light.h"
#include "joint_pose.h"
#include "renderware.h"
#include "maths.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* p between a and b, with a little slack */
#define IN_SPAN(p, a, b) ((p) >= MIN(a, b) - 0.05f && (p) <= MAX(a, b) + 0.05f)

static __inline__ void vector_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void vector_subtract(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ RwV3d vector_negated(RwV3d *v)
{
    RwV3d r;
    RwV3d t;

    vector_copy(&t, v);
    r.x = -t.x;
    r.y = -t.y;
    r.z = -t.z;
    return r;
}

/* a copy that goes through the stack, as the original's does */
static __inline__ RwV3d vector_of(RwV3d *v)
{
    return *v;
}

/* A macro in the original too: its scheduling stops there (verified by the match). */
#define ADD_SCALED(o, v, s) do { \
    (o).x += (v).x * (s); \
    (o).y += (v).y * (s); \
    (o).z += (v).z * (s); \
} while (0)

/* one side of the box: hit when the segment crosses its plane, from either side, inside its corners */
#define TEST_FACE(f) \
    if ((segment_plane_intersect(&start, &way, &box_corners[(f) * 4], &box_face_normals[f], &at, &share) \
         || segment_plane_intersect(&start, &way, &box_corners[(f) * 4], &box_face_normals_neg[f], &at, &share)) \
        && IN_SPAN(at.x, box_corners[(f) * 4].x, box_corners[(f) * 4 + 1].x) \
        && IN_SPAN(at.y, box_corners[(f) * 4].y, box_corners[(f) * 4 + 3].y) \
        && IN_SPAN(at.z, box_corners[(f) * 4].z, box_corners[(f) * 4 + 1].z)) { \
        found[f] = 1; \
        shares[f] = share; \
    }

/* the actor's own data block */
static __inline__ int *box_data(Actor *a)
{
    return (int *)((char *)a + 0x168);
}

float collision_segment_box_entry(Actor *box, RwV3d *from, RwV3d *to, RwV3d *hit)
{
    RwV3d size;
    RwMatrix m;
    float half_x;
    float minus_x;
    float half_z;
    float minus_z;
    float best;
    int i;

    size.x = ((Body *)box->body)->size.x;
    size.y = ((Body *)box->body)->size.y;
    size.z = ((Body *)box->body)->size.z;
    half_x = size.x * 0.5f;
    minus_x = -size.x * 0.5f;
    half_z = size.z * 0.5f;
    minus_z = -size.z * 0.5f;

    /* the four faces' corners: +z, -z, +x, -x */
    box_corners[0].x = minus_x;
    box_corners[0].y = size.y;
    box_corners[0].z = half_z;
    box_corners[1].x = half_x;
    box_corners[1].y = size.y;
    box_corners[1].z = half_z;
    box_corners[2].x = half_x;
    box_corners[2].y = 0.0f;
    box_corners[2].z = half_z;
    box_corners[3].x = minus_x;
    box_corners[3].y = 0.0f;
    box_corners[3].z = half_z;
    box_face_normals[0].x = 0.0f;
    box_face_normals[0].y = 0.0f;
    box_face_normals[0].z = 1.0f;
    box_corners[4].x = half_x;
    box_corners[4].y = size.y;
    box_corners[4].z = minus_z;
    box_corners[5].x = minus_x;
    box_corners[5].y = size.y;
    box_corners[5].z = minus_z;
    box_corners[6].x = minus_x;
    box_corners[6].y = 0.0f;
    box_corners[6].z = minus_z;
    box_corners[7].x = half_x;
    box_corners[7].y = 0.0f;
    box_corners[7].z = minus_z;
    box_face_normals[1].x = 0.0f;
    box_face_normals[1].y = 0.0f;
    box_face_normals[1].z = -1.0f;
    box_corners[8].x = half_x;
    box_corners[8].y = size.y;
    box_corners[8].z = half_z;
    box_corners[9].x = half_x;
    box_corners[9].y = size.y;
    box_corners[9].z = minus_z;
    box_corners[10].x = half_x;
    box_corners[10].y = 0.0f;
    box_corners[10].z = minus_z;
    box_corners[11].x = half_x;
    box_corners[11].y = 0.0f;
    box_corners[11].z = half_z;
    box_face_normals[2].x = -1.0f;
    box_face_normals[2].y = 0.0f;
    box_face_normals[2].z = 0.0f;
    box_corners[12].x = minus_x;
    box_corners[12].y = size.y;
    box_corners[12].z = minus_z;
    box_corners[13].x = minus_x;
    box_corners[13].y = size.y;
    box_corners[13].z = half_z;
    box_corners[14].x = minus_x;
    box_corners[14].y = 0.0f;
    box_corners[14].z = half_z;
    box_corners[15].x = minus_x;
    box_corners[15].y = 0.0f;
    box_corners[15].z = minus_z;
    box_face_normals[3].x = 1.0f;
    box_face_normals[3].y = 0.0f;
    box_face_normals[3].z = 0.0f;

    /* the normals turned by the actor's matrix alone, then the corners by it and the body's position */
    frame_set_matrix((RwMatrix *)&box->right, &m);
    m.pos.x = m.pos.y = m.pos.z = 0.0f;
    RwMatrixUpdate(&m);
    RwV3dTransformPoints(box_face_normals, box_face_normals, 4, &m);
    vec3_normalize_inline(&box_face_normals[0]);
    vec3_normalize_inline(&box_face_normals[1]);
    vec3_normalize_inline(&box_face_normals[2]);
    vec3_normalize_inline(&box_face_normals[3]);
    for (i = 0; i < 4; i++)
        box_face_normals_neg[i] = vector_negated(&box_face_normals[i]);
    body_update_bounds((Body *)box->body);
    m.pos.x = ((Body *)box->body)->pos.x;
    m.pos.y = ((Body *)box->body)->pos.y;
    m.pos.z = ((Body *)box->body)->pos.z;
    RwMatrixUpdate(&m);
    RwV3dTransformPoints(box_corners, box_corners, 16, &m);

    if (box_data(box)[2] & 8) {
        box_segment_from = vector_of(from);
        box_segment_to = vector_of(to);
        memcpy(box_corners_saved, box_corners, sizeof(box_corners));
    }

    {
        RwV3d at;
        float shares[4];
        int found[4];
        RwV3d way_;
        RwV3d way;
        RwV3d start;
        RwV3d point;
        float share;

        memset(found, 0, sizeof(found));
        vector_copy(&start, from);
        vector_subtract(&way_, to, from);
        vector_copy(&way, &way_);
        TEST_FACE(0)
        TEST_FACE(1)
        TEST_FACE(2)
        TEST_FACE(3)

        best = 999999.0f;
        if (!found[0] && !found[1] && !found[2] && !found[3])
            return 0.0f;
        for (i = 0; i < 4; i++) {
            if (found[i] && shares[i] < best)
                best = shares[i];
        }
        point = start;
        ADD_SCALED(point, way, best);
        vector_copy(hit, &point);
        return best;
    }
}
