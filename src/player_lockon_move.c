/* player_lockon_move 0x13b368: the player's movement while locked on a target: faces the target, turns the lock
 * view's direction, starts a dodge roll from the stick, or steps 0.1 along the camera-relative right stick and
 * picks the strafe state. */
#include "player.h"
#include "input.h"
#include "camera_actor.h"
#include "camera_track.h"
#include "attach.h"
#include "chase.h"
#include "system.h"
#include "screen.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f774, int player_aim_flag_774);
OWN(0x40f778, int pad_analog_mode);

int player_lockon_move(Player *p, int flags)
{
    RwV3d v, flat, face_up, tmp;
    RwMatrix m, inv;
    Actor *target;
    RwV3d *tp, *pp;
    int dodge;
    float sx, sy, len, nx, ny;

    player_aim_flag_730 = 1;
    if (lockon_move_vector[0] == 0.0f && lockon_move_vector[1] == 0.0f && lockon_move_vector[2] == 0.0f) {
        camera_forward_vector(&v, &game_camera);
        v.y = 0.0f;
        camera_vu0_normalize(&v);
        lockon_move_vector[0] = v.x;
        lockon_move_vector[2] = v.z;
        lockon_move_vector[1] = v.y;
    }
    camera_lockon_frozen = 0;
    if (pad_analog_mode) {
        if (pad_sticks[0] != 0.0f) {
            vec_rotate_y_table((RwV3d *)lockon_move_vector, (-pad_sticks[0]) * 5.0f * 0.017453292f);
            camera_lockon_frozen = 1;
        }
    } else if (pad_buttons & 1) {
        vec_rotate_y_table((RwV3d *)lockon_move_vector, -0.06544985f);
        camera_lockon_frozen = 1;
    } else if (pad_buttons & 2) {
        vec_rotate_y_table((RwV3d *)lockon_move_vector, 0.06544985f);
        camera_lockon_frozen = 1;
    }
    target = p->target;
    tp = target->attach ? actor_target_position(target->attach) : &target->pos;
    pp = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
    flat.x = tp->x - pp->x;
    flat.y = 0.0f;
    flat.z = tp->z - pp->z;
    camera_vu0_normalize(&flat);
    face_up.x = 0.0f;
    face_up.y = 1.0f;
    face_up.z = 0.0f;
    actor_face_direction((RwMatrix *)&p->actor.right, &flat, &face_up);

    dodge = player_dodge_timer;
    if (dodge == 0) {
        sx = (float)(-pad_stick_x);
        sy = (float)pad_stick_y;
        len = vu0_sqrt(sx * sx + sy * sy);
        nx = 0.0f;
        ny = 0.0f;
        if (dpcmp(fptodp(len), 1e-6) > 0) {
            ny = sy / len;
            nx = sx / len;
        }
        if (nx == 0.0f && ny == 0.0f) {
            player_aim_flag_774 = (pad_buttons & 4) ? 1 : 0;
        } else if (!(flags & 0x40000) && player_aim_flag_774 == 0) {
            player_aim_flag_774 = 0;
        } else {
            float deg, mag;

            camera_forward_vector(&v, &game_camera);
            v.y = 0.0f;
            camera_vu0_normalize(&v);
            dodge_vector[0] = v.x;
            dodge_vector[1] = v.y;
            dodge_vector[2] = v.z;
            mag = fpu_sqrt(nx * nx + ny * ny);
            deg = atan2f(nx / mag, ny / mag) * 57.295776f;
            p->state = PLAYER_DODGE;
            p->actor.anim->state = UPPER_HOLD;
            p->actor.anim->upper_playing = 0;
            if (deg < -150.0f || 150.0f <= deg) {
                player_dodge_direction = 4;
                actor_start_clip(&p->actor, 0xe8, 0x12);
            } else if (deg < -30.0f && -150.0f <= deg) {
                vec_rotate_y_table((RwV3d *)dodge_vector, -1.5707964f);
                player_dodge_direction = 2;
                actor_start_clip(&p->actor, 0xe7, 0x12);
            } else if (-30.0f <= deg && deg < 30.0f) {
                vec_rotate_y_table((RwV3d *)dodge_vector, 3.1415927f);
                player_dodge_direction = 3;
                actor_start_clip(&p->actor, 0xe9, 0x12);
            } else if (30.0f <= deg && deg < 150.0f) {
                player_dodge_direction = 1;
                vec_rotate_y_table((RwV3d *)dodge_vector, 1.5707964f);
                actor_start_clip(&p->actor, 0xe6, 0x12);
            }
            dodge = 10;
            player_dodge_timer = 10;
            player_aim_flag_774 = 0;
        }
    }
    if (dodge <= 0 && (pad_right_stick[0] != 0.0f || pad_right_stick[1] != 0.0f)) {
        float ang, zero = 0.0f;
        RwV3d *np;

        ang = atan2f(-pad_right_stick[0], -pad_right_stick[1]);
        camera_forward_vector(&v, &game_camera);
        flat.x = v.x;
        flat.y = 0.0f;
        flat.z = v.z;
        camera_vu0_normalize(&flat);
        v = flat;
        vec_rotate_y_table(&v, ang);
        pp = &p->actor.pos;
        if (p->actor.attach)
            pp = actor_target_position(p->actor.attach);
        p->actor.last_pos.x = pp->x;
        p->actor.flags2 |= 0x40000;
        p->actor.last_pos.y = pp->y;
        p->actor.last_pos.z = pp->z;
        np = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
        tmp.x = v.x * 0.10000001f;
        tmp.y = v.y * 0.10000001f;
        tmp.z = v.z * 0.10000001f;
        flat.x = np->x + tmp.x;
        flat.y = np->y + tmp.y;
        flat.z = np->z + tmp.z;
        actor_set_body_position(&p->actor, &flat);
        matrix_copy(&m, &p->actor.right);
        /* the player's matrix inverted with its position taken as zero */
        inv.right.x = m.right.x;  inv.right.y = m.up.x;  inv.right.z = m.at.x;
        inv.up.x = m.right.y;     inv.up.y = m.up.y;     inv.up.z = m.at.y;
        inv.at.x = m.right.z;     inv.at.y = m.up.z;     inv.at.z = m.at.z;
        inv.pos.x = -(m.right.x * zero + m.right.y * zero + m.right.z * zero);
        inv.pos.y = -(m.up.x * zero + m.up.y * zero + m.up.z * zero);
        inv.pos.z = -(m.at.x * zero + m.at.y * zero + m.at.z * zero);
        inv.flags = 0;
        inv.pad1 = 0;
        inv.pad2 = 0;
        *(float *)&inv.pad3 = 1.0f;
        vec3_mul_matrix(&flat, &inv, &v);
        ang = -atan2f(flat.x, flat.z);
        if (-0.43633232f <= ang && ang < 0.43633232f)
            p->state = PLAYER_WALK;
        else if (-2.7052603f <= ang && ang < -0.43633232f)
            p->state = PLAYER_SIDE_STEP_LEFT;
        else if (0.43633232f <= ang && ang < 2.7052603f)
            p->state = PLAYER_SIDE_STEP_RIGHT;
        else
            p->state = PLAYER_WALK_BACK;
    } else if (p->state != PLAYER_ONESHOT_CLIP && p->state != PLAYER_DODGE) {
        p->state = p->armed ? PLAYER_WEAPON_POSE : PLAYER_IDLE;
    }
    p->actor.speed = 1e-6f;
    return 1;
}
