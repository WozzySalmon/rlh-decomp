/* camera_apply 0x1100c8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the blend's start is
 * three globals, its vectors sit in blocks of their own, and vec3_lerp takes its fraction second, and it is built as
 * C++).
 * Puts the game camera where the scene camera wants it: eases the eye, look point (or view rows) and field of view
 * from where a blend began (smoothstep over word 21's seconds, in 1/30 steps), or sets them at once; finds the eye's
 * world section. */
#define BUILT_AS_CXX
#include "camera_scene.h"
#include "camera_blend.h"
#include "sound.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f5e8, int camera_blend_finish);
OWN(0x40f5f0, int camera_blend_flag_a);
OWN(0x40f5f4, int camera_blend_flag_b);

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = v->x * k;
    float y = v->y * k;
    float z = v->z * k;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* The length of a vector. */
static __inline__ float length_of(RwV3d *v)
{
    return vu0_sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* Whether two points are the same one. */
static __inline__ int same_point(RwV3d *a, RwV3d *b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

void camera_apply(CameraActor *actor_in, RwV3d *look, RwMatrix *matrix, int lag)
{
    CameraWords *w = &actor_in->words;
    Actor *actor = &actor_in->actor;
    PaddedVec look_point;
    AlignedMatrix rows;       /* the working copy of *matrix, eased and handed to camera_set_view_rows */
    AlignedMatrix current;    /* the camera's own rows when no look point was saved */
    PaddedVec eye;
    PaddedVec dest;

    if (w->state == 2)
        return;
    camera_eye_position(&eye.v, &game_camera);
    copy_vec3(&dest.v, POSITION(actor));
    if (look)
        copy_vec3(&look_point.v, look);
    if (matrix)
        rows = *(AlignedMatrix *)matrix;
    if (camera_blend_finish) {
        w->blend_time = w->blend_used;
        camera_set_section(&game_camera, w->eye_section);
        camera_blend_finish = 0;
    }
    if (w->blend_time < w->blend_used) {
        if (w->blend_used > 0.0f) {
            float s;

            if (camera_blend_flag_a == 0)
                camera_blend_flag_a = 1;
            if (camera_blend_flag_b == 0)
                camera_blend_flag_b = 1;
            if (w->blend_time == 0.0f) {
                PaddedVec here;

                copy_vec3(&camera_blend_eye.v, &eye.v);
                camera_position(&here.v, &game_camera);
                {
                    float x = here.v.x;
                    float y = here.v.y;
                    float z = here.v.z;

                    camera_blend_look.v.x = x;
                    camera_blend_look.v.y = y;
                    camera_blend_look.v.z = z;
                }
                camera_rotation(&game_camera, &camera_blend_rotation.m);
            }
            w->blend_time = w->blend_time + 0.033333335f;
            if (w->blend_time > w->blend_used)
                w->blend_time = w->blend_used;
            s = w->blend_time / w->blend_used;
            s = (3.0f - (s + s)) * (s * s);
            vec3_lerp(&dest.v, s, &camera_blend_eye.v, POSITION(actor));
            if (look) {
                if (camera_blend_look.v.x + camera_blend_look.v.y + camera_blend_look.v.z != 0.0f) {
                    vec3_lerp(&look_point.v, s, &camera_blend_look.v, look);
                } else {
                    camera_look_at(&game_camera, &look_point.v);
                    look = 0;
                    camera_rotation(&game_camera, &current.m);
                    matrix = &current.m;
                }
            }
            if (matrix) {
                vec3_lerp(&rows.m.right, s, &camera_blend_rotation.m.right, &matrix->right);
                vec3_lerp(&rows.m.up, s, &camera_blend_rotation.m.up, &matrix->up);
                vec3_lerp(&rows.m.at, s, &camera_blend_rotation.m.at, &matrix->at);
            }
            {
                float now = camera_fov(&game_camera);

                if (now != w->view_window) {
                    now = now + (w->view_window - now) * s;
                    camera_set_view_window(&game_camera, 0, now, now, 1.4285715f);
                }
            }
        } else {
            w->blend_time = 0.0f;
        }
    } else {
        float fov = w->view_window;

        w->blend_used = w->blend;
        if (camera_fov(&game_camera) != fov)
            camera_set_view_window(&game_camera, 0, fov, fov, 1.4285715f);
        if (lag) {
            PaddedVec step;
            float len;

            {
                PaddedVec apart;

                sub_vec3(&apart.v, &dest.v, &eye.v);
                scale_vec3(&step.v, &apart.v, 0.2f);
            }
            len = length_of(&step.v);
            if (len > 0.4f)
                scale_vec3(&step.v, &step.v, 0.4f / len);
            {
                PaddedVec sum;

                add_vec3(&sum.v, &eye.v, &step.v);
                copy_vec3(&dest.v, &sum.v);
            }
        }
    }
    if (!same_point(&dest.v, &eye.v)) {
        w->eye_section = camera_place_at_point(&game_camera, &dest.v);
        if (w->forced_section != -1) {
            w->eye_section = w->forced_section;
            camera_set_section(&game_camera, w->forced_section);
        }
    }
    if (look)
        camera_look_at(&game_camera, &look_point.v);
    if (matrix)
        camera_set_view_rows(&game_camera, &rows.m);
}
