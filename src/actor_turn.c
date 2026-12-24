/* actor_turn 0x13d570: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is scoped
 * 16-byte vectors with inline helpers, each small number is compared as a double, and the two stick frames are two
 * globals, and it is built as C++).
 * Turns the controlled actor to face the way the stick points, relative to the camera's stick frame. Keyboard bits
 * (flags) stand in for the stick unless bit 0x1000 asks for the pad's. Inside the stick's dead zone it does nothing
 * (0). Else the target heading comes from the stick vector, the actor's current heading from its forward axis, and
 * it turns toward the target by at most 30 degrees an update (verified from the disassembly). */
#define BUILT_AS_CXX
#include "player.h"
#include "chase.h"
#include "system.h"
#include "input.h"
#include "maths.h"
#include "attach.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f7b8, int player_fine_move_enabled);

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* o = the forward axis of the actor's matrix, or of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* The size of a number, worked out as a double (verified: the soft-float calls). */
static __inline__ double size_of(double d)
{
    double zero = 0.0;

    if (d < zero)
        d = zero - d;
    return d;
}

/* v made one long; left alone when every part is under 1e-6 (verified). */
#define NORMALIZE_GUARDED(V) \
    { \
        if (!(size_of((V).x) < 1e-6 && size_of((V).y) < 1e-6 && size_of((V).z) < 1e-6)) { \
            PaddedVec r; \
 \
            scale_vec3(&r.v, &(V), 1.0f / vu0_sqrt((V).x * (V).x + (V).y * (V).y + (V).z * (V).z)); \
            copy_vec3(&(V), &r.v); \
        } \
    }

/* *v made one long; left alone when it is zero. */
static __inline__ void normalize_nonzero(RwV3d *v)
{
    if (v->x != 0.0f || v->y != 0.0f || v->z != 0.0f) {
        PaddedVec r;

        scale_vec3(&r.v, v, 1.0f / vu0_sqrt(v->x * v->x + v->y * v->y + v->z * v->z));
        copy_vec3(v, &r.v);
    }
}

/* atan2's answer as a heading in degrees: a negative angle gives its size, else 360 less (verified). */
static __inline__ float heading_of(float angle)
{
    if (angle < 0.0f)
        return (float)size_of(angle) * 57.295776f;
    return 360.0f - (float)size_of(angle) * 57.295776f;
}

/* o = v without its height. */
static __inline__ void flatten(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = 0.0f;
    o->z = v->z;
}

int actor_turn(Player *p, int flags)
{
    Actor *actor = &p->actor;
    float x = 0.0f;
    float y = 0.0f;

    if (flags & 0x1000) {
        x = (float)pad_ports[0].analog[2];
        y = (float)pad_ports[0].analog[3];
    } else {
        if (player_fine_move_enabled)
            return 0;
        if (flags & 2) {
            if (flags & 4)
                y = -127.0f;
            else if (flags & 8)
                y = 127.0f;
            if (flags & 0x10)
                x = -127.0f;
            else if (flags & 0x20)
                x = 127.0f;
        } else {
            if (flags & 4)
                y = -32.0f;
            else if (flags & 8)
                y = 32.0f;
            if (flags & 0x10)
                x = -32.0f;
            else if (flags & 0x20)
                x = 32.0f;
        }
        stick_set(0, x, y);
    }
    if (__builtin_fabsf(x) > 10.0f || __builtin_fabsf(y) > 10.0f) {
        float length;
        float target;
        float current;

        player_turn_heading = -666.0f;
        if (camera_refocus) {
            float sx = stick_copy[0];
            float sy = stick_copy[1];
            PaddedVec now;
            PaddedVec next;
            PaddedVec stick;
            PaddedVec held;
            float turn;
            float now_squared = x * x + y * y;
            float held_squared = sx * sx + sy * sy;

            if ((double)now_squared < (double)held_squared * 0.5) {
                camera_refocus = 0;
                camera_hold_pending = 0;
            }
            flatten(&now.v, &stick_frame.direction);
            flatten(&next.v, &stick_frame_next.direction);
            set_vec3(&stick.v, x, 0.0f, y);
            set_vec3(&held.v, sx, 0.0f, sy);
            NORMALIZE_GUARDED(now.v)
            NORMALIZE_GUARDED(next.v)
            NORMALIZE_GUARDED(stick.v)
            NORMALIZE_GUARDED(held.v)
            turn = acosf(now.v.x * next.v.x + now.v.y * next.v.y + now.v.z * next.v.z);
            if (acosf(stick.v.x * held.v.x + stick.v.y * held.v.y + stick.v.z * held.v.z) > 0.43633232f
                || (!camera_hold_pending && turn < 0.08726646f)) {
                camera_refocus = 0;
                camera_hold_pending = 0;
            }
        }
        if (camera_hold_pending)
            y = -y;
        length = vu0_sqrt(x * x + y * y);
        target = heading_of(atan2f(x / length, -(y / length)));
        {
            PaddedVec here;
            RwMatrix m;

            actor_forward(&here.v, actor);
            matrix_identity(&m);
            {
                PaddedVec dir;
                PaddedVec up;

                stick_frame.direction.z = -stick_frame.direction.z;
                copy_vec3(&dir.v, &stick_frame.direction);
                set_vec3(&up.v, 0.0f, 1.0f, 0.0f);
                actor_face_direction(&m, &dir.v, &up.v);
            }
            {
                PaddedVec there;

                set_vec3(&there.v, 0.0f, 0.0f, 0.0f);
                vec3_transform_many(&m, &there.v.x, &here.v.x, 1);
                normalize_nonzero(&there.v);
                current = heading_of(atan2f(there.v.x, -there.v.z));
                player_turn_heading = 360.0f - current;
                {
                    PaddedVec frame;
                    RwMatrix face;
                    float heading;

                    matrix_identity(&face);
                    stick_frame.direction.y = 0.0f;
                    stick_frame.direction.z = -stick_frame.direction.z;
                    copy_vec3(&frame.v, &stick_frame.direction);
                    {
                        PaddedVec dir;
                        PaddedVec up;

                        copy_vec3(&dir.v, &frame.v);
                        set_vec3(&up.v, 0.0f, 1.0f, 0.0f);
                        actor_face_direction(&face, &dir.v, &up.v);
                    }
                    copy_vec3(&actor->right, &face.right);
                    copy_vec3(&actor->up, &face.up);
                    copy_vec3(&actor->forward, &face.at);
                    if (current == target)
                        heading = target;
                    else if (target < current)
                        heading = heading_step_down(current, target, 30.0f);
                    else
                        heading = heading_step_up(current, target, 30.0f);
                    actor_rotate_y(actor, (int)(heading * 2048.0f / 360.0f));
                    {
                        PaddedVec still;

                        set_vec3(&still.v, 0.0f, 0.0f, 0.0f);
                        copy_vec3(&actor->velocity, &still.v);
                    }
                }
            }
        }
        return 1;
    }
    camera_refocus = 0;
    return 0;
}
