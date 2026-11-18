/* player_fire_shot 0x13c6b0: UNCHECKED (match_check.py: NO MATCH, 204 words differ, ours 563 words, original 563;
 * the prologue's parameter copies interleave differently inside the save set, the negation block stores dir before
 * pitched.at, the aim block's vec register choice and its three copy-in stores (deleted as redundant where the
 * original keeps them), the tail's weapon-data base (s1 plus a copy to s7 where the original uses a2) and the shot
 * block's second base and store order).
 * Every block's shape now follows the original's: the prologue save set, the scope-start and velocity bases, the
 * aim arms' copy-in stores, the sin/pad/clamp block, the shared ready store, one shared return at `out`, and the
 * forward vector stored through scope_view.forward off the record's base. Left is register choice and a few
 * instruction orders: the prologue's parameter copies interleave differently inside the save set (5 words), the
 * negation block stores `dir` before `pitched.at`, the aim block's vec registers differ (it wants $f0/$f3/$f2) and
 * its copy-in stores are deleted as redundant where the original keeps them, and the shot block reads the readout
 * off one built base ($t1) where ours reads it off s0 plus a second base for the forward vector.
 * the scoped weapon's view (inferred): the first call starts the scope view (saves the camera, aims it along the
 * player's target or the weapon's facing), every call turns the view by the stick or buttons, zooms it with
 * buttons 0x100000 / 0x200000 (2.865 to 90 degrees), places the camera at `pos`, fills the scope readout block
 * (scope_view) and tells the weapon (messages 0x13, 100, and 99 to fire, 0x60 when it can't). Always returns 1. */
#include "player.h"
#include "actor_kind.h"
#include "light.h"
#include "chase.h"
#include "input.h"
#include "hud.h"
#include "camera_scene.h"
#include "sound.h"
#include "attach.h"

OWN(0x40f738, int scope_view_active);
OWN(0x40f740, int player_scope_view_flag);
OWN(0x40f7b0, int scope_start_done);       /* the zeroing of scope_start_velocity has been done (inferred) */
OWN(0x40f7a8, float scope_yaw);            /* degrees, -180 to 180 (verified use) */
OWN(0x40f7ac, float scope_pitch);          /* degrees, -45 to 45 (verified use) */
OWN(0x40f7b4, int scope_fov_ready);        /* scope_fov has been read from the camera (inferred) */
OWN(0x4111f4, float scope_fov);            /* the scope view's current view angle, degrees (verified use) */

/* The unit vector of *vec on VU0, through a copy in the caller's 12-byte slot (as iris_door_deform's
 * unit_vector: x off the slot's address, y and z through it). */
static __inline__ void unit_vector(RwV3d *vec, RwV3d *slot)
{
    RwV3d *t = slot;

    __asm__("" : "=&r"(t) : "0"(t));
    t->x = vec->x;
    t->y = vec->y;
    t->z = vec->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(t) : "memory");
    vec->x = slot->x;
    vec->y = t->y;
    vec->z = t->z;
}

/* The original reaches the player's and the weapon's data blocks (from +0x168) by a base pointer: offsets below are from that base. */
#define DATA(base, offset, type) (*(type *)((char *)(base) + (offset)))
#define SCOPE_FLOAT(offset) (*(float *)((char *)&scope_view + (offset)))

int player_fire_shot(Player *in_p, int in_buttons, RwV3d *in_pos, float range)
{
    /* nudge: pin the original's long-lived values to their registers */
    register Player *p asm("$19");
    register RwV3d *pos asm("$20");
    register int buttons asm("$18") = in_buttons;
    register char *pd asm("$22");
    register Weapon *w asm("$17");
    register char *wd asm("$23");
    RwV3d dir;
    RwV3d tmp;
    RwV3d vec;
    RwMatrix pitched;
    RwMatrix yawed;
    float shot[20];
    int reply;
    float sin_fov, pitch_in, yaw_in, fov, ready;
    float deg30, inv30, yaw_delta, pitch_delta;
    int alt, spent;
    int ret;

    asm("" : "=r"(p) : "0"(in_p));
    asm("" : "=r"(pos) : "0"(in_pos));
    pd = ACTOR_DATA(p);
    asm("" : "=r"(pd) : "0"(pd));

    if (scope_start_done == 0) {
        float zero = 0.0f;
        RwV3d *v = &scope_start_velocity;
        float *px = &scope_start_velocity.x;   /* nudge: the original keeps a second base for the x store */

        asm("" : "=f"(zero) : "0"(zero));
        asm("" : "=r"(px) : "0"(px));
        scope_start_done = 1;
        v->y = zero;
        v->z = zero;
        px[0] = zero;
    }
    w = DATA(pd, 0x74, Weapon *);
    wd = ACTOR_DATA(w);
    player_scope_view_flag = (DATA(wd, 0x1c, int) >> 14) & 1;
    if (scope_view_active == 0) {
        scope_view_active = 1;
        if (player_scope_view_flag == 0) {
            set_ambient_colour(1, 0.0f, 1.0f, 0.0f);
            light_set_shot_flag();
        }
        {
            register float zero asm("$f12") = 0.0f;

            asm("" : "=f"(zero) : "0"(zero));
            scope_pitch = zero;
            default_view_window = game_camera.fov;
            scope_yaw = zero;
        }
        camera_eye_position(&dir, &game_camera);
        scope_saved_eye.x = dir.x;
        scope_saved_eye.y = dir.y;
        scope_saved_eye.z = dir.z;
        matrix_copy(scope_saved_view, game_camera.view);
        camera_set_view_window(&game_camera, 0, range, range, 1.4285715f);
        {
            /* nudge: a pointer local keeps the original's second base for the y and z stores (`addiu v1,s3,240`) */
            RwV3d *vel = &p->actor.velocity;

            vel->x = scope_start_velocity.x;
            p->state = PLAYER_IDLE;
            vel->y = scope_start_velocity.y;
            vel->z = scope_start_velocity.z;
        }
        if (p->target != 0) {
            actor_send_message(p->target, (Actor *)p, MSG_AIM_POINT, (int)&tmp, 0);
            asm volatile("" ::: "$f0");   /* nudge: with $f0 clobbered the vec.x/vec.y subtraction results land in the registers the original uses (cf. r1863) */
            vec.x = tmp.x - pos->x;
            vec.y = tmp.y - pos->y;
            vec.z = tmp.z - pos->z;
            dir.x = vec.x;
            dir.y = vec.y;
            dir.z = vec.z;
            unit_vector(&dir, &vec);
        } else {
            float *src;
            float x;

            if (w->actor.attach != 0) {
                src = (float *)((char *)path_point_position(w->actor.attach) + 32);
                x = src[0];
            } else {
                src = &w->actor.forward.x;
                x = src[0];
            }
            tmp.x = x;
            tmp.y = src[1];
            tmp.z = src[2];
            tmp.y = 0.0f;
            dir.x = tmp.x;
            dir.y = tmp.y;
            dir.z = tmp.z;
            unit_vector(&dir, &tmp);
        }
        matrix_from_direction(&scope_base_view, &dir);
    }
    if (scope_fov_ready == 0) {
        scope_fov = camera_fov(&game_camera);
        scope_fov_ready = 1;
    }
    sin_fov = sin_table[(int)(scope_fov * 2048.0f / 360.0f) & 0x7ff];
    pitch_in = 0.0f;
    yaw_in = 0.0f;
    if (buttons & 0x1000) {
        /* the two stick words are read off one built base (0x34fdc0 + 0x120, + 0x124), so they
         * are this record's members, not the header's flat pad_stick_x/pad_stick_y */
        pitch_in = (float)pad_ports[0].analog[3] * 0.0078125f;
        yaw_in = (float)-pad_ports[0].analog[2] * 0.0078125f;
    } else {
        if (buttons & 4)
            pitch_in = -1.0f;
        else if (buttons & 8)
            pitch_in = 1.0f;
        if (buttons & 0x10)
            yaw_in = 1.0f;
        else if (buttons & 0x20)
            yaw_in = -1.0f;
    }
    /* fix (2): the original materialises 30.0 and 0.033333335 once for both products, and
     * computes both deltas before it adds the first (its scheduler holds the second chain up) */
    deg30 = 30.0f;
    inv30 = 0.033333335f;
    yaw_delta = yaw_in * deg30 * inv30 * sin_fov;
    pitch_delta = pitch_in * deg30 * inv30 * sin_fov;
    scope_yaw = scope_yaw + yaw_delta;
    if (scope_yaw > 180.0f)
        scope_yaw = -180.0f;
    else if (scope_yaw < -180.0f)
        scope_yaw = 180.0f;
    scope_pitch = scope_pitch + pitch_delta;
    if (scope_pitch > 45.0f)
        scope_pitch = 45.0f;
    else if (scope_pitch < -45.0f)
        scope_pitch = -45.0f;
    matrix_rotate_y(&yawed, &scope_base_view, scope_yaw * 0.017453292f);
    matrix_rotate_x(&pitched, &yawed, scope_pitch * 0.017453292f);
    pitched.right.x = -pitched.right.x;
    pitched.right.y = -pitched.right.y;
    pitched.right.z = -pitched.right.z;
    pitched.at.x = -pitched.at.x;
    pitched.at.y = -pitched.at.y;
    pitched.at.z = -pitched.at.z;
    dir.x = pitched.at.x;
    dir.y = pitched.at.y;
    dir.z = pitched.at.z;
    fov = scope_fov;
    if (buttons & 0x100000)
        fov = scope_fov - 1.0f;
    else if (buttons & 0x200000)
        fov = scope_fov + 1.0f;
    if (fov < 2.865f)
        fov = 2.865f;
    else if (fov > 90.0f)
        fov = 90.0f;
    if (fov != camera_fov(&game_camera))
        camera_set_view_window(&game_camera, 0, fov, fov, 1.4285715f);
    scope_fov = fov;
    camera_set_view_rows(&game_camera, &pitched);
    camera_place_at_point(&game_camera, pos);
    SCOPE_FLOAT(0x00) = pos->x;
    SCOPE_FLOAT(0x04) = pos->y;
    SCOPE_FLOAT(0x08) = pos->z;
    camera_forward_vector(&dir, &game_camera);
    scope_view.forward.x = dir.x;
    scope_view.forward.y = dir.y;
    scope_view.forward.z = dir.z;
    camera_right_vector(&dir, &game_camera);
    SCOPE_FLOAT(0x20) = dir.x;
    SCOPE_FLOAT(0x24) = dir.y;
    SCOPE_FLOAT(0x28) = dir.z;
    SCOPE_FLOAT(0x5c) = 1.0f / sin_fov;
    SCOPE_FLOAT(0x60) = fov * 0.017453292f;
    scope_view.angle_a = scope_pitch;
    scope_view.angle_b = 180.0f - atan2f(scope_forward[0], scope_forward[2]) * 57.295776f;
    reply = 0;
    actor_send_message((Actor *)DATA(pd, 0x74, Weapon *), (Actor *)p, MSG_AMMO, (int)&reply, 0);
    /* fix (3): one local for the value both arms store, so the store is shared after the join */
    if (reply > 0)
        ready = 1.0f - DATA(wd, 0xc8, float) * DATA(wd, 0x40, float);
    else
        ready = 0.0f;
    scope_view.ready = ready;
    actor_send_message((Actor *)DATA(pd, 0x74, Weapon *), (Actor *)p, 100, (int)&scope_view, 0);
    ret = 1;
    if ((buttons & 0x20040) == 0)
        goto out;
    w = DATA(pd, 0x74, Weapon *);
    wd = ACTOR_DATA(w);
    alt = 0;
    if ((buttons & 0x40) == 0)
        alt = (DATA(wd, 0x1c, unsigned int) & 0x10) != 0;
    spent = 0;
    if (alt == 0) {
        if (DATA(wd, 0x1c, unsigned int) & 8) {
            if (DATA(wd, 0x48, int) > 0) {
                if (DATA(wd, 0x48, int) <= DATA(wd, 0xd0, int))
                    goto decided;
            } else {
                goto read_wait;
            }
        }
        goto read_wait;
    } else {
        if (DATA(wd, 0x1c, unsigned int) & 8) {
            if (DATA(wd, 0x78, int) > 0) {
                if (DATA(wd, 0x78, int) <= DATA(wd, 0xd4, int))
                    goto decided;
            } else {
                goto read_alt_wait;
            }
        }
        goto read_alt_wait;
    }
read_wait:
    spent = DATA(wd, 0xc8, float) <= 0.0f;
    goto decided;
read_alt_wait:
    spent = DATA(wd, 0xcc, float) <= 0.0f;
decided:
    asm volatile("" ::: "$2");   /* nudge: keeps $v0 out of the reply/spent tests so they take the original's registers (cf. r1863) */
    if (reply == 0) {
        actor_send_message((Actor *)DATA(pd, 0x74, Weapon *), (Actor *)p, 0x60, 0, 0);
    } else if (spent && (scope_view.target == 0 || scope_view.target->kind != KIND_NPC)) {
        asm volatile("" ::: "$9");   /* nudge: keeps $t1 out of the shot block; its reads then come off the one base the original uses (cf. r1863) */
        shot[0] = pos->x;
        shot[1] = pos->y;
        shot[2] = pos->z;
        shot[4] = SCOPE_FLOAT(0x30);
        shot[5] = SCOPE_FLOAT(0x34);
        shot[6] = SCOPE_FLOAT(0x38);
        shot[8] = SCOPE_FLOAT(0x40);
        shot[9] = SCOPE_FLOAT(0x44);
        shot[10] = SCOPE_FLOAT(0x48);
        shot[12] = scope_forward[0];
        shot[13] = scope_forward[1];
        shot[14] = scope_forward[2];
        *(Actor **)&shot[16] = scope_view.target;
        *(int *)&shot[17] = alt;
        actor_send_message((Actor *)DATA(pd, 0x74, Weapon *), (Actor *)p, 99, (int)shot, 0);
    }
out:
    return ret;
}
