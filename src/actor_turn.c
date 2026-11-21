/* actor_turn 0x13d570: turns the controlled actor to face the way the stick points, relative to the camera's stick
 * frame. Keyboard bits (flags) stand in for the stick unless bit 0x1000 asks for the pad's. Inside the stick's
 * dead zone it does nothing (0). Else the target heading comes from the stick vector, the actor's current heading
 * from its forward axis, and it turns toward the target by at most 30 degrees an update (verified from the
 * disassembly). */
#include "player.h"
#include "chase.h"
#include "system.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f7b8, int player_fine_move_enabled);

/* The guarded normalisation the compiler inlined: a vector with every part under 1e-6 is left alone (verified). */
static void normalize_guarded(float *x, float *y, float *z)
{
    double d;
    float inv;

    d = (double)*x;
    if (d < 0) d = 0 - d;
    if (d < 1e-6) {
        d = (double)*y;
        if (d < 0) d = 0 - d;
        if (d < 1e-6) {
            d = (double)*z;
            if (d < 0) d = 0 - d;
            if (d < 1e-6)
                return;
        }
    }
    inv = 1.0f / vu0_sqrt(*x * *x + *y * *y + *z * *z);
    *z = inv * *z;
    *x = inv * *x;
    *y = inv * *y;
}

/* atan2's answer as a heading in degrees: a negative angle gives its size, else 360 less (verified). */
static float heading_of(float angle)
{
    double d = (double)angle;

    if (angle < 0.0f) {
        if (d < 0) d = 0 - d;
        return (float)d * 57.295776f;
    }
    if (d < 0) d = 0 - d;
    return 360.0f - (float)d * 57.295776f;
}

int actor_turn(Player *p, int flags)
{
    Actor *actor = &p->actor;
    float x = 0.0f, y = 0.0f;          /* the stick: x is f24, y is f23 */
    float xx, yy, len, target, current, a, b;
    int negate = 0;
    RwV3d v[4];
    RwV3d here, t;
    RwMatrix m, face;
    RwV3d dir, up;
    RwV3d *src;

    if (flags & 0x1000) {
        y = (float)pad_stick_y;
        x = (float)pad_stick_x;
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
    if (!(__builtin_fabsf(x) > 10.0f) && !(__builtin_fabsf(y) > 10.0f)) {
        camera_refocus = 0;
        return 0;
    }
    player_turn_heading = -666.0f;
    xx = x * x;
    if (camera_refocus) {
        float sx = stick_copy[0], sy = stick_copy[1];

        if ((double)(xx + y * y) < (double)(sx * sx + sy * sy) * 0.5) {
            camera_refocus = 0;
            camera_hold_pending = 0;
        }
        v[0].x = stick_frames[0].direction.x; v[0].y = 0.0f; v[0].z = stick_frames[0].direction.z;
        v[1].x = stick_frames[1].direction.x; v[1].y = 0.0f; v[1].z = stick_frames[1].direction.z;
        v[2].x = x; v[2].y = 0.0f; v[2].z = y;
        v[3].x = sx; v[3].y = 0.0f; v[3].z = sy;
        normalize_guarded(&v[0].x, &v[0].y, &v[0].z);
        normalize_guarded(&v[1].x, &v[1].y, &v[1].z);
        normalize_guarded(&v[2].x, &v[2].y, &v[2].z);
        normalize_guarded(&v[3].x, &v[3].y, &v[3].z);
        a = acosf(v[0].x * v[1].x + v[0].y * v[1].y + v[0].z * v[1].z);
        b = acosf(v[2].x * v[3].x + v[2].y * v[3].y + v[2].z * v[3].z);
        if (b > 0.43633232f) {
            camera_refocus = 0;
            camera_hold_pending = 0;
        } else if (camera_hold_pending) {
            negate = 1;
        } else if (a < 0.08726646f) {
            camera_refocus = 0;
            camera_hold_pending = 0;
        }
    } else if (camera_hold_pending) {
        negate = 1;
    }
    if (negate)
        y = -y;
    yy = y * y;
    len = vu0_sqrt(xx + yy);
    target = heading_of(atan2f(x / len, -(y / len)));

    if (actor->attach)
        src = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
    else
        src = &actor->forward;
    here = *src;
    matrix_identity(&m);
    dir.x = stick_frames[0].direction.x;
    dir.y = stick_frames[0].direction.y;
    dir.z = -stick_frames[0].direction.z;
    up.x = 0.0f; up.y = 1.0f; up.z = 0.0f;
    stick_frames[0].direction.z = dir.z;
    actor_face_direction(&m, &dir, &up);
    t.x = 0.0f; t.y = 0.0f; t.z = 0.0f;
    vec3_transform_many(&m, &t.x, &here.x, 1);
    if (t.x != 0.0f || t.y != 0.0f || t.z != 0.0f) {
        float inv = 1.0f / vu0_sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
        t.z = inv * t.z;
        t.x = inv * t.x;
        t.y = inv * t.y;
    }
    current = heading_of(atan2f(t.x, -t.z));
    player_turn_heading = 360.0f - current;

    matrix_identity(&face);
    stick_frames[0].direction.y = 0.0f;
    stick_frames[0].direction.z = -stick_frames[0].direction.z;
    dir.x = stick_frames[0].direction.x;
    dir.y = stick_frames[0].direction.y;
    dir.z = stick_frames[0].direction.z;   /* the frame's own z: negated above, put back here */
    up.x = 0.0f; up.y = 1.0f; up.z = 0.0f;
    actor_face_direction(&face, &dir, &up);
    actor->right = face.right;
    actor->up = face.up;
    actor->forward = face.at;
    if (current != target) {
        if (target < current)
            target = heading_step_down(current, target, 30.0f);
        else
            target = heading_step_up(current, target, 30.0f);
    }
    actor_rotate_y(actor, (int)((target * 2048.0f) / 360.0f));
    actor->velocity.x = 0.0f; actor->velocity.y = 0.0f; actor->velocity.z = 0.0f;
    return 1;
}
