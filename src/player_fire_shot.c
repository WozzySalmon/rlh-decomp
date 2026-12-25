/* player_fire_shot 0x13c6b0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, and the shot's record is filled in the original's order, and it is
 * built as C++).
 * The scoped weapon's view (inferred): the first call starts the scope view (saves the camera, aims it along the
 * player's target or the weapon's facing), every call turns the view by the stick or buttons, zooms it with buttons
 * 0x100000 / 0x200000 (2.865 to 90 degrees), places the camera at `pos`, fills the scope readout block (scope_view)
 * and tells the weapon (messages 0x13, 100, and 99 to fire, 0x60 when it can't). Always returns 1. */
#define BUILT_AS_CXX
#include "player.h"
#include "actor_kind.h"
#include "light.h"
#include "chase.h"
#include "input.h"
#include "hud.h"
#include "camera_scene.h"
#include "sound.h"
#include "attach.h"
#include "maths.h"

OWN(0x40f738, int scope_view_active);
OWN(0x40f740, int player_scope_view_flag);
OWN(0x40f7b0, int scope_start_done);       /* the zeroing of scope_start_velocity has been done (inferred) */
OWN(0x40f7a8, float scope_yaw);            /* degrees, -180 to 180 (verified use) */
OWN(0x40f7ac, float scope_pitch);          /* degrees, -45 to 45 (verified use) */
OWN(0x40f7b4, int scope_fov_ready);        /* scope_fov has been read from the camera (inferred) */
OWN(0x4111f4, float scope_fov);            /* the scope view's current view angle, degrees (verified use) */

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

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* o = the forward axis of the actor's matrix, or of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* The player's data block at actor +0x168, only the word this function reads. */
typedef struct HandData {
    char unknown_00[0x74];       /* +0x00..+0x73 Player's words before weapon; not read here (verified) */
    Weapon *weapon;              /* +0x74 (+0x1dc) */
} HandData;

/* A weapon's data block at actor +0x168, only the words this function reads. */
typedef struct WeaponData {
    char unknown_00[0x1c];       /* +0x00..+0x1b Weapon.model to pickup_size (weapon.h); not read here (verified) */
    unsigned int mode_flags;     /* +0x1c (+0x184) */
    char unknown_20[0x20];       /* +0x20..+0x3f Weapon.tint to field_1a4 (weapon.h); not read here (verified) */
    float fire_rate;             /* +0x40 (+0x1a8) */
    char unknown_44[0x04];       /* +0x44 Weapon.capacity (weapon.h); not read here (verified) */
    int burst_limit;             /* +0x48 (+0x1b0) */
    char unknown_4c[0x2c];       /* +0x4c..+0x77 Weapon.fire_range to alt_fire_rate (weapon.h); not read here
                                  * (verified) */
    int alt_burst_limit;         /* +0x78 (+0x1e0) */
    char unknown_7c[0x4c];       /* +0x7c..+0xc7 Weapon's alt_fire_range to lock_duration and +0x22c (weapon.h); not
                                  * read here (verified) */
    float wait;                  /* +0xc8 (+0x230) */
    float alt_wait;              /* +0xcc (+0x234) */
    int shots;                   /* +0xd0 (+0x238) */
    int alt_shots;               /* +0xd4 (+0x23c) */
} WeaponData;

/* Message 99's data: a shot from the scope (roles inferred). */
typedef struct ScopeShot {
    PaddedVec from;
    PaddedVec hit;
    PaddedVec normal;
    PaddedVec forward;
    Actor *target;               /* +0x40 */
    int alt;                     /* +0x44 the alternate fire */
} ScopeShot;

/* 1 when the weapon's wait is over and its burst is not used up. */
static __inline__ int weapon_can_fire(WeaponData *w, int alt)
{
    int ready;

    if (!alt) {
        ready = 0;
        if (!(w->mode_flags & 8) || w->burst_limit <= 0 || w->shots < w->burst_limit) {
            if (w->wait <= 0.0f)
                ready = 1;
        }
    } else {
        ready = 0;
        if (!(w->mode_flags & 8) || w->alt_burst_limit <= 0 || w->alt_shots < w->alt_burst_limit) {
            if (w->alt_wait <= 0.0f)
                ready = 1;
        }
    }
    return ready;
}

int player_fire_shot(Player *p, int buttons, RwV3d *pos, float range)
{
    HandData *hand = (HandData *)ACTOR_DATA(p);
    Weapon *weapon;
    WeaponData *w;
    PaddedVec dir;
    float zoom;
    float pitch;
    float yaw;
    float tilt;
    float turn;
    float fov;
    int rounds;

    if (!scope_start_done) {
        set_vec3(&scope_start_velocity, 0.0f, 0.0f, 0.0f);
        scope_start_done = 1;
    }
    weapon = hand->weapon;
    w = (WeaponData *)ACTOR_DATA(weapon);
    player_scope_view_flag = ((int)w->mode_flags >> 14) & 1;
    if (!scope_view_active) {
        scope_view_active = 1;
        if (!player_scope_view_flag) {
            set_ambient_colour(1, 0.0f, 1.0f, 0.0f);
            light_set_shot_flag();
        }
        scope_yaw = 0.0f;
        scope_pitch = 0.0f;
        default_view_window = game_camera.fov;
        camera_eye_position(&dir.v, &game_camera);
        {
            float x = dir.v.x;
            float y = dir.v.y;
            float z = dir.v.z;
            scope_saved_eye.x = x;
            scope_saved_eye.y = y;
            scope_saved_eye.z = z;
        }
        matrix_copy(scope_saved_view, game_camera.view);
        camera_set_view_window(&game_camera, 0, range, range, 1.4285715f);
        p->state = PLAYER_IDLE;
        copy_vec3(&p->actor.velocity, &scope_start_velocity);
        if (p->target) {
            PaddedVec aim;

            actor_send_message(p->target, (Actor *)p, MSG_AIM_POINT, (int)&aim, 0);
            {
                PaddedVec d;

                sub_vec3(&d.v, &aim.v, pos);
                copy_vec3(&dir.v, &d.v);
            }
            vec3_normalize_inline(&dir.v);
        } else {
            {
                PaddedVec forward;

                actor_forward(&forward.v, &weapon->actor);
                set_vec3(&dir.v, forward.v.x, 0.0f, forward.v.z);
            }
            vec3_normalize_inline(&dir.v);
        }
        matrix_from_direction(&scope_base_view, &dir.v);
    }
    if (!scope_fov_ready) {
        scope_fov = camera_fov(&game_camera);
        scope_fov_ready = 1;
    }
    zoom = sin_table[(int)(scope_fov * 2048.0f / 360.0f) & 0x7ff];
    pitch = 0.0f;
    yaw = 0.0f;
    if (buttons & 0x1000) {
        pitch = (float)pad_ports[0].analog[3] * 0.0078125f;
        yaw = (float)-pad_ports[0].analog[2] * 0.0078125f;
    } else {
        if (buttons & 4)
            pitch = -1.0f;
        else if (buttons & 8)
            pitch = 1.0f;
        if (buttons & 0x10)
            yaw = 1.0f;
        else if (buttons & 0x20)
            yaw = -1.0f;
    }
    turn = yaw * 30.0f * 0.033333335f * zoom;
    tilt = pitch * 30.0f * 0.033333335f * zoom;
    scope_yaw += turn;
    if (scope_yaw > 180.0f)
        scope_yaw = -180.0f;
    else if (scope_yaw < -180.0f)
        scope_yaw = 180.0f;
    scope_pitch += tilt;
    if (scope_pitch > 45.0f)
        scope_pitch = 45.0f;
    else if (scope_pitch < -45.0f)
        scope_pitch = -45.0f;
    {
        RwMatrix view;
        RwMatrix yawed;

        matrix_rotate_y(&yawed, &scope_base_view, scope_yaw * 0.017453292f);
        matrix_rotate_x(&view, &yawed, scope_pitch * 0.017453292f);
        neg_vec3(&view.right, &view.right);
        neg_vec3(&dir.v, &view.at);
        copy_vec3(&view.at, &dir.v);
        fov = scope_fov;
        if (buttons & 0x100000)
            fov -= 1.0f;
        else if (buttons & 0x200000)
            fov += 1.0f;
        if (fov < 2.865f)
            fov = 2.865f;
        else if (fov > 90.0f)
            fov = 90.0f;
        if (fov != camera_fov(&game_camera))
            camera_set_view_window(&game_camera, 0, fov, fov, 1.4285715f);
        scope_fov = fov;
        camera_set_view_rows(&game_camera, &view);
        camera_place_at_point(&game_camera, pos);
        copy_vec3(&scope_view.eye, pos);
        camera_forward_vector(&dir.v, &game_camera);
        copy_vec3(&scope_view.forward, &dir.v);
        camera_right_vector(&dir.v, &game_camera);
        copy_vec3(&scope_view.right, &dir.v);
        scope_view.zoom = 1.0f / zoom;
        scope_view.fov = fov * 0.017453292f;
        scope_view.angle_a = scope_pitch;
        scope_view.angle_b = 180.0f - atan2f(scope_view.forward.x, scope_view.forward.z) * 57.295776f;
        rounds = 0;
        actor_send_message((Actor *)hand->weapon, (Actor *)p, MSG_AMMO, (int)&rounds, 0);
        scope_view.ready = rounds > 0 ? 1.0f - w->wait * w->fire_rate : 0.0f;
        actor_send_message((Actor *)hand->weapon, (Actor *)p, 100, (int)&scope_view, 0);
        if (buttons & 0x20040) {
            WeaponData *gun = (WeaponData *)ACTOR_DATA(hand->weapon);
            int alt = 0;
            int ready;

            if (!(buttons & 0x40))
                if (gun->mode_flags & 0x10)
                    alt = 1;
            ready = weapon_can_fire(gun, alt);
            if (rounds == 0 || !ready) {
                if (rounds == 0)
                    actor_send_message((Actor *)hand->weapon, (Actor *)p, 0x60, 0, 0);
            } else if (!scope_view.target || scope_view.target->kind != KIND_NPC) {
                ScopeShot shot;

                copy_vec3(&shot.from.v, pos);
                copy_vec3(&shot.forward.v, &scope_view.forward);
                shot.target = scope_view.target;
                copy_vec3(&shot.normal.v, &scope_view.normal);
                copy_vec3(&shot.hit.v, &scope_view.hit);
                shot.alt = alt;
                actor_send_message((Actor *)hand->weapon, (Actor *)p, 99, (int)&shot, 0);
            }
        }
    }
    return 1;
}
