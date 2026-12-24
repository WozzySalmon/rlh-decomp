/* player_scope_camera 0x13bea0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors
 * are scoped 16-byte locals moved by whole-vector inline helpers, the bob's sine is read before the count goes up,
 * and it is built as C++: its sibling scopes share stack slots).
 * The view from a guided missile (verified from the disassembly; names inferred): `zoom` is the missile actor
 * (player_fire passes guided_projectile) and `buttons` the input bits. The first call saves the camera, puts the
 * guiding player to PLAYER_IDLE with the start velocity and probes the floor under the missile; every call turns the
 * missile by the stick (bit 0x1000) or buttons 0x10 / 0x20, zooms it, steers its velocity along its facing, hovers
 * it over the floor with a small sine bob, places the camera on it and fills the scope readouts (message 100 to the
 * controlled actor). Always returns 1. */
#define BUILT_AS_CXX
#include "player.h"
#include "hud.h"
#include "camera_scene.h"
#include "attach.h"
#include "input.h"
#include "sound.h"
#include "camera_track.h"
#include "chase.h"
#include "collision.h"
#include "camera.h"
#include "maths.h"

OWN(0x40f798, int missile_start_done);       /* missile_start_velocity has been zeroed (inferred) */
OWN(0x40f73c, int player_scope_pending_end);   /* the missile view is on (the header's name) */
OWN(0x40f784, int guided_projectile);
OWN(0x40f788, float missile_turn);           /* this update's turn, degrees (inferred) */
OWN(0x40f78c, int missile_flag_78c);         /* cleared when the view starts (open) */
OWN(0x40f79c, float missile_zoom);           /* the missile view's zoom, moved by the stick's pitch (inferred) */
OWN(0x40f77c, float missile_zoom_min);       /* its lower limit (inferred) */
OWN(0x40f780, float missile_zoom_max);       /* its upper limit (inferred) */
OWN(0x40f794, float missile_turn_speed);     /* degrees a second, 30 to 120, rises while the stick is held out (inferred) */
OWN(0x40f7a0, float missile_floor_probe);    /* how far below the missile the floor is looked for (inferred) */
OWN(0x40f7a4, float missile_floor_jump);     /* a floor height change over this is ignored (inferred) */
OWN(0x4111f0, float missile_hover);          /* the missile's height over the guiding player's eye when the view starts (inferred) */
OWN(0x4111ec, int missile_bob_count);        /* updates since the view started, drives the bob (inferred) */
OWN(0x4111e0, float missile_floor);          /* the floor height under the missile (inferred) */
OWN(0x4111e4, float missile_floor_prev);     /* the floor height one update ago (inferred) */
OWN(0x4111e8, float missile_floor_step);     /* the change between them (inferred) */

#define MD(type, off) (*(type *)(md + (off)))   /* a field of the missile's data block at +0x168 */

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void copy_all(RwV3d *dst, RwV3d *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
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

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

int player_scope_camera(float fov, int zoom, int buttons)
{
    Actor *missile = (Actor *)zoom;
    char *md = ACTOR_DATA(missile);
    float yaw, pitch, turn;

    if (missile_start_done == 0) {
        missile_start_velocity.y = missile_start_velocity.x = 0.0f;
        missile_start_done = 1;
        missile_start_velocity.z = 0.0f;
    }
    if (player_scope_pending_end == 0) {
        PaddedVec eye;
        PaddedVec at;
        PaddedVec probe;

        camera_last_class = 67;
        default_view_window = game_camera.fov;
        player_scope_pending_end = 1;
        missile_turn = 0.0f;
        missile_flag_78c = 0;
        camera_eye_position(&eye.v, &game_camera);
        {
            float x = eye.v.x, y = eye.v.y, z = eye.v.z;

            scope_saved_eye.x = x;
            scope_saved_eye.y = y;
            scope_saved_eye.z = z;
        }
        matrix_copy(scope_saved_view, game_camera.view);
        camera_set_view_window(&game_camera, 0, fov, fov, 1.4285715f);
        if (missile->owner) {
            ((Player *)missile->owner)->state = PLAYER_IDLE;
            copy_vec3(&missile->owner->velocity, &missile_start_velocity);
        }
        missile_zoom = 1.5f;
        copy_vec3(&eye.v, controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos);
        copy_vec3(&at.v, missile->attach ? actor_target_position(missile->attach) : &missile->pos);
        missile_hover = at.v.y - eye.v.y;
        at.v.x = eye.v.x;
        at.v.z = eye.v.z;
        copy_vec3(&probe.v, &at.v);
        missile_floor = missile_floor_prev = collision_floor_height_below(&probe.v, 0, missile_floor_probe);
        missile_bob_count = 0;
    }
    matrix_copy(&scope_base_view, missile->attach ? (void *)path_point_position(missile->attach) : (void *)&missile->right);
    pitch = 0.0f;
    yaw = 0.0f;
    if (buttons & 0x1000) {
        yaw = (float)-pad_ports[0].analog[2] * 0.0078125f;
        pitch = (float)pad_ports[0].analog[3] * 0.0078125f;
    } else if (buttons & 0x10) {
        yaw = 1.0f;
    } else if (buttons & 0x20) {
        yaw = -1.0f;
    }
    turn = yaw * missile_turn_speed * 0.033333335f;
    missile_zoom += (pitch + pitch) * 0.033333335f;
    if (missile_zoom < missile_zoom_min)
        missile_zoom = missile_zoom_min;
    else if (missile_zoom > missile_zoom_max)
        missile_zoom = missile_zoom_max;
    if (__builtin_fabsf(yaw) > 0.9f && missile_turn_speed < 120.0f)
        missile_turn_speed += 1.0f;
    else if (missile_turn_speed > 30.0f)
        missile_turn_speed -= 0.5f;
    else
        missile_turn_speed = 30.0f;
    missile_turn = turn;
    {
        PaddedVec at;
        PaddedVec right;
        PaddedVec old;   /* the velocity before this update, read and not used again (verified) */
        RwMatrix m;
        PaddedVec vel;
        PaddedVec p;
        PaddedVec q;

        matrix_identity(&m);
        matrix_rotate_y(&m, &scope_base_view, turn * 0.017453292f);
        copy_vec3(&at.v, &m.at);
        neg_vec3(&right.v, &m.right);
        player_orient_to_direction(missile, &at.v, &right.v);
        set_vec3(&old.v, MD(float, 112), MD(float, 116), MD(float, 120));
        {
            float speed = MD(float, 60);

            if (missile->attach)
                copy_vec3(&p.v, &((RwMatrix *)path_point_position(missile->attach))->at);
            else
                copy_vec3(&p.v, &missile->forward);
            scale_vec3(&vel.v, &p.v, speed);
        }
        MD(float, 112) = vel.v.x;
        MD(float, 116) = 0.0f;
        MD(float, 120) = vel.v.z;
        neg_vec3(&m.right, &m.right);
        neg_vec3(&p.v, &m.at);
        copy_vec3(&m.at, &p.v);
        copy_vec3(&p.v, missile->attach ? actor_target_position(missile->attach) : &missile->pos);
        missile_floor_prev = missile_floor;
        copy_vec3(&q.v, &p.v);
        missile_floor = collision_floor_height_below(&q.v, 0, missile_floor_probe);
        missile_floor_step = __builtin_fabsf(missile_floor_prev - missile_floor);
        if (missile_floor_step > missile_floor_jump)
            missile_floor = missile_floor_prev;
        {
            RwV3d *pos = &missile->pos;
            float s = sin_table[(int)((float)missile_bob_count * 0.20943953f * 2048.0f / 6.2831855f) & 0x7ff];
            missile_bob_count++;
            missile->flags |= 0x2000000;
            pos->x = p.v.x;
            p.v.y = missile_floor + missile_hover + s * 0.1f;
            pos->y = p.v.y;
            pos->z = p.v.z;
        }
        camera_place_at_point(&game_camera, &p.v);
        camera_set_view_rows(&game_camera, &m);
        if (game_camera.fov != fov)
            camera_set_view_window(&game_camera, 0, fov, fov, 1.4285715f);
        copy_vec3((RwV3d *)&scope_view, &p.v);
        camera_forward_vector(&q.v, &game_camera);
        copy_vec3(&scope_view.forward, &q.v);
        if (missile->attach)
            copy_vec3(&q.v, &((RwMatrix *)path_point_position(missile->attach))->at);
        else
            copy_vec3(&q.v, &missile->forward);
        scope_view.angle_a = atan2f(q.v.y, vu0_sqrt(q.v.x * q.v.x + q.v.z * q.v.z)) * 57.295776f;
        scope_view.angle_b = 180.0f - atan2f(q.v.x, q.v.z) * 57.295776f;
    }
    if (yaw != 0.0f || pitch != 0.0f)
        scope_view.zoom = atan2f(yaw, pitch) * 57.295776f;
    else
        scope_view.zoom = 1000.0f;
    actor_send_message(missile, controlled_actor, 100, (int)&scope_view, 0);
    *(float *)((char *)&scope_view + 88) = scope_view.range / MD(float, 60);
    if (buttons & 0x10000000) {
        int ret = 1;

        guided_projectile = 0;
        MD(int, 104) = ret;
        return ret;
    }
    return 1;
}
