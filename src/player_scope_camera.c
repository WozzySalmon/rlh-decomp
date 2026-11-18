/* player_scope_camera 0x13bea0: UNCHECKED (match_check.py: NO MATCH, 181 words differ, ours 514 words, original
 * 515; the first floor probe now matches up to the call, but the probe's store order, the floor-result copy, the
 * camera-save block's argument order and the later register and store order still differ).
 * The view from a guided missile (verified from the disassembly; names inferred): `zoom` is the missile actor
 * (player_fire passes guided_projectile) and `buttons` the input bits. The first call saves the camera, puts the
 * guiding player to PLAYER_IDLE with the start velocity and probes the floor under the missile; every call turns the
 * missile by the stick (bit 0x1000) or buttons 0x10 / 0x20, zooms it, steers its velocity along its facing, hovers
 * it over the floor with a small sine bob, places the camera on it and fills the scope readouts (message 100 to
 * the controlled actor). Always returns 1. */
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
#define SV(type, off) (*(type *)((char *)&scope_view + (off)))

int player_scope_camera(float fov, int zoom, int buttons)
{
    Actor *missile = (Actor *)zoom;
    register char *md asm("$20") = ACTOR_DATA(missile);   /* nudge: its data block stays in $20 */
    register RwV3d *mpos asm("$19");  /* nudge: keep the missile position pointer in s3 */
    RwV3d *fp;
    float qy;
    int btns = buttons;
    float eye[4];
    float look[4];
    float probe[4];
    RwMatrix m;
    RwMatrix *pm;
    float vel[4];
    float cam[4];
    float fwd[4];
    RwV3d *q;
    float yaw_in, pitch_in, turn, f, ground;
    float prev;
    register float speed asm("$f4");   /* nudge: the original keeps the turn speed in f4 */
    float speed2;
    float p0, p1, p2, pf;
    int i;

    if (missile_start_done == 0) {
        float zero = 0.0f;

        missile_start_velocity.y = zero;
        missile_start_velocity.x = zero;
        missile_start_done = 1;
        missile_start_velocity.z = zero;
    }
    if (player_scope_pending_end == 0) {
        register Actor *owner asm("$4");  /* nudge: the original reads missile->owner into a0 */
        register float e0 asm("$f3");  /* nudge: eye x stays in f3 across the probe */
        register float e2 asm("$f2");  /* nudge: eye z stays in f2 across the probe */
        register RwV3d *pq0 asm("$2");  /* nudge: the first facing pointer lives in v0 */
        float *pp;

        camera_last_class = 67;
        default_view_window = game_camera.fov;
        player_scope_pending_end = 1;
        missile_turn = 0.0f;
        missile_flag_78c = 0;
        camera_eye_position((RwV3d *)eye, &game_camera);
        asm volatile("" ::: "memory");  /* nudge: keep the saved-eye stores in order */
        scope_saved_eye.x = eye[0];
        scope_saved_eye.y = eye[1];
        scope_saved_eye.z = eye[2];
        matrix_copy(scope_saved_view, game_camera.view);
        camera_set_view_window(&game_camera, 0, fov, fov, 1.4285715f);
        owner = missile->owner;
        if (owner) {
            RwV3d *ov = &owner->velocity;  /* nudge: build the velocity base before the state store */

            ((Player *)owner)->state = PLAYER_IDLE;
            ov->x = missile_start_velocity.x;
            ov->y = missile_start_velocity.y;
            ov->z = missile_start_velocity.z;
        }
        missile_zoom = 1.5f;
        q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
        eye[0] = q->x;
        eye[1] = q->y;
        eye[2] = q->z;
        if (missile->attach) {
            pq0 = actor_target_position(missile->attach);
            mpos = &missile->pos;
        } else {
            mpos = &missile->pos;
            pq0 = mpos;
        }
        look[0] = pq0->x;
        qy = pq0->y;
        e0 = eye[0];
        e2 = eye[2];
        missile_hover = qy - eye[1];
        pp = probe;
        pp[0] = e0;
        pp[1] = qy;
        pp[2] = e2;
        look[0] = e0;
        look[1] = qy;
        look[2] = e2;
        ground = collision_floor_height_below((RwV3d *)probe, 0, missile_floor_probe);
        missile_bob_count = 0;
        missile_floor = ground;
        missile_floor_prev = ground;
    }
    matrix_copy(&scope_base_view, missile->attach ? (void *)path_point_position(missile->attach) : (void *)&missile->right);
    pitch_in = 0.0f;
    yaw_in = pitch_in;
    if (btns & 0x1000) {
        yaw_in = (float)-pad_ports[0].analog[2] * 0.0078125f;
        pitch_in = (float)pad_ports[0].analog[3] * 0.0078125f;
    } else {
        if (btns & 0x10)
            yaw_in = 1.0f;
        else if (btns & 0x20)
            yaw_in = -1.0f;
    }
    speed = missile_turn_speed;
    speed2 = speed;
    turn = yaw_in * speed * 0.033333335f;
    missile_zoom += (pitch_in + pitch_in) * 0.033333335f;
    if (missile_zoom < missile_zoom_min)
        missile_zoom = missile_zoom_min;
    else if (missile_zoom_max < missile_zoom)
        missile_zoom = missile_zoom_max;
    if (__builtin_fabsf(yaw_in) > 0.9f && speed2 < 120.0f)
        missile_turn_speed = speed + 1.0f;
    else if (30.0f < speed2)
        missile_turn_speed = speed - 0.5f;
    else
        missile_turn_speed = 30.0f;
    missile_turn = turn;
    pm = &m;
    matrix_identity(pm);
    matrix_rotate_y(pm, &scope_base_view, turn * 0.017453292f);
    eye[0] = m.at.x;
    eye[1] = m.at.y;
    eye[2] = m.at.z;
    look[0] = -m.right.x;
    look[1] = -m.right.y;
    look[2] = -m.right.z;
    player_orient_to_direction(missile, (RwV3d *)eye, (RwV3d *)look);
    p0 = MD(float, 112);
    p1 = MD(float, 116);
    p2 = MD(float, 120);
    pf = MD(float, 60);
    probe[0] = p0;
    probe[1] = p1;
    probe[2] = p2;
    f = pf;
    {
        register float cam0 asm("$f1");  /* nudge: the facing's x arrives in f1 */
        if (missile->attach) {
            q = (RwV3d *)((char *)path_point_position(missile->attach) + 32);
            cam0 = q->x;
        } else {
            q = &missile->forward;
            cam0 = q->x;
        }
        cam[0] = cam0;
        cam[1] = q->y;
        cam[2] = q->z;
        asm("" : "=m"(cam[0]) : "0"(cam[0]));  /* nudge: the original reloads cam from its stack slots */
        asm("" : "=m"(cam[1]) : "0"(cam[1]));
        asm("" : "=m"(cam[2]) : "0"(cam[2]));
    }
    {
        float vx, vy, vz;
        vy = f * cam[1];
        vx = f * cam[0];
        vz = f * cam[2];
        {
            register float rx asm("$f6"), ry asm("$f4"), rz asm("$f1");  /* nudge: -right */
            register float ax asm("$f5"), ay asm("$f2"), az asm("$f0");  /* nudge: -at */
            asm("" : "=m"(m.right.x), "=m"(m.right.y), "=m"(m.right.z) : "0"(m.right.x), "1"(m.right.y), "2"(m.right.z), "m"(cam[2]));  /* nudge: right loads after cam's stores */
            asm("" : "=m"(m.at.x), "=m"(m.at.y), "=m"(m.at.z) : "0"(m.at.x), "1"(m.at.y), "2"(m.at.z), "m"(cam[2]));  /* nudge: at loads after cam's stores */
            rx = -m.right.x;
            ry = -m.right.y;
            rz = -m.right.z;
            ax = -m.at.x;
            ay = -m.at.y;
            az = -m.at.z;
            vel[1] = vy;
            MD(float, 112) = vx;
            MD(float, 120) = vz;
            m.right.x = rx;
            m.right.y = ry;
            m.right.z = rz;
            m.at.x = ax;
            m.at.y = ay;
            m.at.z = az;
            vel[0] = vx;
            vel[2] = vz;
            MD(float, 116) = 0.0f;
            cam[0] = ax;
            cam[1] = ay;
            cam[2] = az;
        }
    }
    {
        float qx;

        register RwV3d *pq asm("$2");  /* nudge: the second facing pointer lives in v0 */

        pq = missile->attach ? actor_target_position(missile->attach) : mpos;
        prev = missile_floor;
        qx = pq->x;
        cam[0] = qx;
        cam[1] = pq->y;
        cam[2] = pq->z;
        missile_floor_prev = prev;
        fp = fwd;
        fwd[0] = qx;
        fwd[1] = pq->y;
        fwd[2] = pq->z;
        ground = collision_floor_height_below(fp, 0, missile_floor_probe);
    }
    missile_floor = ground;
    missile_floor_step = __builtin_fabsf(missile_floor_prev - ground);
    if (missile_floor_jump < missile_floor_step)
        missile_floor = missile_floor_prev;
    i = missile_bob_count;
    missile_bob_count = i + 1;
    {
        register int mask asm("$5") = 0x2000000;  /* nudge: the flag mask is in a1 */
        asm("" : "=r"(mask) : "0"(mask));  /* nudge: the mask is built before the bob constants */
        missile->flags |= mask;
    }
    mpos->x = cam[0];
    cam[1] = missile_floor + missile_hover + sin_table[(int)((float)i * 0.20943953f * 2048.0f / 6.2831855f) & 0x7ff] * 0.1f;   /* 0.20943953f: the original loads 0x3e567751 at 0x13c3fc (verified; was 0.20943952f, one bit low) */
    mpos->y = cam[1];
    mpos->z = cam[2];
    camera_place_at_point(&game_camera, (RwV3d *)cam);
    camera_set_view_rows(&game_camera, pm);
    if (game_camera.fov != fov)
        camera_set_view_window(&game_camera, 0, fov, fov, 1.4285715f);
    SV(float, 0) = cam[0];
    SV(float, 4) = cam[1];
    SV(float, 8) = cam[2];
    camera_forward_vector(fp, &game_camera);
    SV(float, 16) = fwd[0];   /* scope_forward is the scope view block's +0x10 (verified) */
    SV(float, 20) = fwd[1];
    SV(float, 24) = fwd[2];
    q = missile->attach ? (RwV3d *)((char *)path_point_position(missile->attach) + 32) : &missile->forward;
    fwd[0] = q->x;
    fwd[1] = q->y;
    fwd[2] = q->z;
    {
        float len = vu0_sqrt(fwd[0] * fwd[0] + fwd[2] * fwd[2]);

        SV(float, 100) = atan2f(fwd[1], len) * 57.295776f;
    }
    SV(float, 104) = 180.0f - atan2f(fwd[0], fwd[2]) * 57.295776f;
    if (yaw_in != 0.0f || pitch_in != 0.0f)
        SV(float, 92) = atan2f(yaw_in, pitch_in) * 57.295776f;
    else
        SV(float, 92) = 1000.0f;
    actor_send_message(missile, controlled_actor, 100, (int)&scope_view, 0);
    SV(float, 88) = SV(float, 80) / MD(float, 60);
    if (btns & 0x1000000) {
        guided_projectile = 0;
        MD(int, 104) = 1;
    }
    return 1;
}
