/* camera_track 0x111908: the scene camera's tracking, run each update for
 * the camera in force. Its class (word 3, '@'..'J'; 'I' while the combat
 * override is on) picks how it is placed: '@' and 'D' look at the subject
 * from where they stand, 'A' sits at the subject looking back, 'B' keeps
 * its own rows, 'C' follows the subject (eased, swung round by the shoulder
 * buttons, free look), 'E' / 'F' ride a spline beside the subject, 'G' / 'H'
 * walk a spline, 'I' locks on to a target, 'J' hangs from a joint. A scope
 * or guided view releases every scene camera instead. The tail records the
 * class and blends the fog by the distance from the camera's start. */
#include "camera_track.h"
#include "camera_blend.h"
#include "attach.h"
#include "chase.h"
#include "gameplay.h"
#include "path.h"
#include "player.h"
#include "screen.h"
#include "sound.h"
#include "system.h"
#include "water.h"
#include "weapon.h"
#include "world.h"
#include "collision.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f5d8, int camera_focus_reset_done);
OWN(0x40f5dc, CameraActor *scene_camera_current);
OWN(0x40f5e0, CameraActor *scene_camera_release);
OWN(0x40f5e4, float camera_lag_distance);
OWN(0x40f610, CameraActor *camera_queued_current);
OWN(0x40f614, CameraActor *camera_queued_release);
OWN(0x40f618, int camera_swap_pending);
OWN(0x40f61c, CameraActor *camera_swap_target);
OWN(0x40f620, int camera_last_class);
OWN(0x40f624, CameraActor *camera_last_tracked);
OWN(0x40f628, int camera_spline_side);
OWN(0x40f62c, float camera_idle_time);
OWN(0x40f630, int camera_swing);
OWN(0x40f634, int camera_turn_held);
OWN(0x40f638, float camera_cut_distance);
OWN(0x40f63c, float camera_turn_angle);
OWN(0x40f640, int camera_spline_f_started);
OWN(0x40f644, int camera_spline_e_started);
OWN(0x40f648, int camera_lockon_blocked);
OWN(0x40f64c, int camera_lockon_countdown);
OWN(0x41116c, unsigned int camera_follow_stamp);
OWN(0x411170, Actor *camera_lockon_target);
OWN(0x411174, int camera_lockon_held);
OWN(0x411178, unsigned int camera_lockon_update);

#define SUBJECT_POS(a)  ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)
/* the rows of an actor's matrix (right, up, forward, position), or of its path point's */
#define SUBJECT_ROWS(a) ((a)->attach ? (RwMatrix *)path_point_position((a)->attach) : (RwMatrix *)&(a)->right)

/* the part of camera_track shared by classes 'E' and 'F': the camera sits on the spline beside the
 * subject; word 25 picks how it is aimed (verified: both classes' code is the same instructions
 * apart from the tangent they use and what follows) */
static void spline_side_camera(CameraActor *camera, Actor *subject, RwV3d *look, RwV3d *tangent, int is_e)
{
    Actor *self = &camera->actor;
    CameraWords *w = &camera->words;
    RwV3d e, target, u, v;
    RwMatrix m;
    RwV3d *p;
    int side;

    if (pad_pressed & 1) {
        if (!cinematic_mode_get() && !w->word33 && (!is_e || ACTOR_HEALTH(controlled_actor) > 0)) {
            RwV3d spline_point, forward, toward;

            camera_focus_reset(1);
            camera_forward_vector(&forward, &game_camera);
            camera_spline_start = camera_path_end_toward(&toward, &forward, w->spline, camera_spline_start);
            camera_spline_start = path_spline_nearest(&spline_point, look, w->spline, tangent,
                                                      w->distance * 0.5f + 0.5f, camera_spline_start);
            self->pos.x = spline_point.x;
            self->pos.y = spline_point.y;
            self->pos.z = spline_point.z;
            self->flags |= ACTOR_MOVED;
            camera_look_point(self, subject, 17, look);
            w->blend_used = 0.0f;
            camera_focus_reset_done = 1;
            camera_lag_distance = 0.0f;
        }
    }
    if (w->look_mode == 2) {
        camera_apply(camera, 0, SUBJECT_ROWS(self), camera_lag_distance != 0.0f);
    } else if (w->look_mode == 1 || w->look_mode == 4) {
        float dx, dy, dz, dot;

        p = SUBJECT_POS(self);
        target.x = p->x;
        target.y = p->y;
        target.z = p->z;
        dx = look->x - p->x;
        dy = look->y - p->y;
        dz = look->z - p->z;
        dot = dx * tangent->x + dy * tangent->y + dz * tangent->z;
        if (0.0f < dot) {
            side = 1;
            target.x = p->x + tangent->x;
            target.y = p->y + tangent->y;
            target.z = p->z + tangent->z;
        } else {
            side = -1;
            target.x = p->x - tangent->x;
            target.y = p->y - tangent->y;
            target.z = p->z - tangent->z;
        }
        if (side != camera_spline_side && !camera_focus_reset_done) {
            camera_focus_reset_done = 1;
            camera_focus_reset(0);
        }
        camera_spline_side = side;
        if (w->look_mode == 4) {
            float zero, angle;

            p = SUBJECT_POS(self);
            u.x = target.x - p->x;
            u.z = target.z - p->z;
            u.y = 0.0f;
            camera_vu0_normalize(&u);
            p = SUBJECT_POS(self);
            v.x = look->x - p->x;
            v.z = look->z - p->z;
            v.y = 0.0f;
            camera_vu0_normalize(&v);
            zero = v.y;
            angle = acosf(u.x * v.x + u.y * v.y + u.z * v.z) * 57.2957764f;
            if (30.0f < angle)
                angle = 30.0f;
            if (zero <= u.x * v.z - u.z * v.x)
                angle = 360.0f - angle;
            if (zero < angle) {
                matrix_identity(&m);
                angle = angle * 0.017453292f;
                matrix_turn_y(&m, &m, (int)(angle * 2048.0f / 6.2831855f));
                vec3_mul_matrix(&e, &m, &u);
            } else {
                e.x = u.x;
                e.y = u.y;
                e.z = u.z;
            }
            p = SUBJECT_POS(self);
            e.x = e.x + p->x;
            e.y = e.y + p->y;
            e.z = e.z + p->z;
        } else {
            e.x = target.x;
            e.y = target.y;
            e.z = target.z;
        }
        camera_apply(camera, &e, 0, camera_lag_distance != 0.0f);
    } else if (w->look_mode == 3) {
        float dx, dy, dz, cx, cz, cosine, zero;
        int index;

        p = SUBJECT_POS(self);
        target.x = p->x;
        target.y = p->y;
        target.z = p->z;
        dx = look->x - p->x;
        dy = look->y - p->y;
        dz = look->z - p->z;
        zero = 0.0f;
        cz = tangent->x * dy - tangent->y * dx;
        cx = tangent->y * dz - tangent->z * dy;
        index = (int)(w->spline_angle * 2048.0f / 360.0f) & TURN_MASK;
        cosine = cos_table[index];
        cz = cz * cosine;
        cx = cx * cosine;
        if (zero < dx * cx + dy * zero + dz * cz) {
            side = 1;
            target.x = target.x + cx;
            target.z = target.z + cz;
            target.y = target.y + zero;
        } else {
            side = -1;
            target.x = target.x - cx;
            target.z = target.z - cz;
            target.y = target.y - zero;
        }
        if (side != camera_spline_side) {
            camera_focus_reset(0);
            camera_focus_reset_done = 1;
        }
        camera_spline_side = side;
        camera_apply(camera, &target, 0, camera_lag_distance != 0.0f);
    } else {
        camera_apply(camera, look, 0, camera_lag_distance != 0.0f);
    }
    if (!is_e)
        camera_lag_distance = vec3_distance_squared(SUBJECT_POS(self), look);
}

/* the inverse of a rotation matrix with a position, as the original inlines it: the three rows
 * transposed, the position turned into the new frame and negated (verified) */
static void matrix_invert_rotation(RwMatrix *m)
{
    float *f = (float *)m;
    float right_x = f[0], right_y = f[1], right_z = f[2];
    float up_x = f[4], up_y = f[5], up_z = f[6];
    float at_x = f[8], at_y = f[9], at_z = f[10];
    float pos_x = f[12], pos_y = f[13], pos_z = f[14];
    float along_right = pos_x * right_x + pos_y * right_y + pos_z * right_z;
    float along_at = pos_x * at_x + pos_y * at_y + pos_z * at_z;
    float along_up = pos_x * up_x + pos_y * up_y + pos_z * up_z;

    f[1] = up_x;
    f[2] = at_x;
    f[4] = right_y;
    f[6] = at_y;
    f[8] = right_z;
    f[9] = up_z;
    f[12] = -along_right;
    f[13] = -along_up;
    f[14] = -along_at;
    f[3] = 0.0f;
    f[7] = 0.0f;
    f[11] = 0.0f;
    f[15] = 1.0f;
}

void camera_track(CameraActor *camera)
{
    Actor *self = &camera->actor;
    CameraWords *w = &camera->words;
    Actor *subject;
    int cls;
    RwV3d look;
    RwV3d *p;

    camera_focus_reset_done = 0;
    if (scope_camera_restored && !player_aim_flag_730) {
        scope_camera_restored = 0;
        w->word42 = w->blend;
        w->blend_used = w->blend;
    }
    if (self->type != 'C')
        camera_free_look_state = 0;
    if (camera_scene_suspended || scope_view_active || player_scope_pending_end) {
        /* a scope or guided view is up: release every scene camera */
        camera_saved_current = scene_camera_current;
        camera_saved_release = scene_camera_release;
        scene_camera_current = 0;
        scene_camera_release = 0;
        if (!camera_saved_valid && (scope_view_active || player_scope_pending_end)) {
            camera_saved_by = camera;
            camera_saved_valid = 1;
        }
        if ((unsigned int)(w->class_id - 67) >= 2 && w->state == 1)
            w->state = 0;
        return;
    }
    subject = camera_follow_target();
    cls = w->class_id;
    if (player_aim_flag_730) {
        cls = 'I';
        if (camera_last_class != 'I')
            player_empty_hook((struct Player *)controlled_actor);
    } else if (camera_last_class == 'I') {
        w->word42 = w->blend;
        w->blend_used = 0.0f;
    }
    switch (cls) {
    case 'D': {
        RwV3d *mine = SUBJECT_POS(self);
        RwV3d *theirs = SUBJECT_POS(subject);

        if (mine->y < theirs->y) {
            if (camera == scene_camera_release)
                scene_camera_release = 0;
            goto finish;
        }
        if (scene_camera_release) {
            float here = vec3_distance_squared(SUBJECT_POS(self), SUBJECT_POS(subject));
            float there = vec3_distance_squared(SUBJECT_POS(&scene_camera_release->actor), SUBJECT_POS(subject));

            if (there < here)
                goto finish;
        }
        if (!actor_sight_line(self, subject))
            goto finish;
        if (scene_camera_current) {
            scene_camera_release = camera;
            goto finish;
        }
        if (camera != scene_camera_release) {
            scene_camera_release = camera;
            camera_setup(camera);
        }
    }
        /* fall through */
    case '@':
        camera_look_point(self, subject, 17, &look);
        camera_apply(camera, &look, 0, 0);
        break;
    case 'A': {
        RwMatrix m;
        RwV3d saved_pos;
        int saved_section;

        p = &self->pos;
        saved_pos.x = p->x;
        saved_pos.y = p->y;
        saved_pos.z = p->z;
        saved_section = w->forced_section;
        if (cls == w->class_id) {
            p = SUBJECT_POS(subject);
            self->pos.x = p->x;
            self->flags |= ACTOR_MOVED;
            p = SUBJECT_POS(subject);
            self->pos.z = p->z;
            self->flags |= ACTOR_MOVED;
        } else {
            RwMatrix *rows;
            RwV3d up, fwd, lift, behind;

            p = SUBJECT_POS(subject);
            look.x = p->x;
            look.y = p->y;
            look.z = p->z;
            rows = SUBJECT_ROWS(subject);
            up = rows->up;
            up.x = up.x * 1.7f;
            up.y = up.y * 1.7f;
            up.z = up.z * 1.7f;
            fwd = rows->at;
            behind.x = fwd.x * 0.4f;
            behind.y = fwd.y * 0.4f;
            behind.z = fwd.z * 0.4f;
            lift.x = up.x + behind.x;
            lift.y = up.y + behind.y;
            lift.z = up.z + behind.z;
            look.x = look.x + lift.x;
            look.y = look.y + lift.y;
            look.z = look.z + lift.z;
            self->pos.x = look.x;
            self->pos.y = look.y;
            w->forced_section = -1;
            self->pos.z = look.z;
            self->flags |= ACTOR_MOVED;
        }
        m = *SUBJECT_ROWS(subject);
        m.right.x = -m.right.x;
        m.right.y = -m.right.y;
        m.right.z = -m.right.z;
        m.at.x = -m.at.x;
        m.at.y = -m.at.y;
        m.at.z = -m.at.z;
        camera_apply(camera, 0, &m, 0);
        if (cls != w->class_id) {
            self->pos.x = saved_pos.x;
            self->pos.y = saved_pos.y;
            self->pos.z = saved_pos.z;
            self->flags |= ACTOR_MOVED;
            w->forced_section = saved_section;
        }
        break;
    }
    case 'B': {
        RwMatrix m;

        m = *SUBJECT_ROWS(self);
        camera_apply(camera, 0, &m, 0);
        break;
    }
    case 'C': {
        RwV3d d, a, b, e, lk;
        RwV3d *fw;
        float angle_a, angle_b, idle;
        int moved;

        if (camera_cut_pending) {
            fw = subject->attach ? (RwV3d *)((char *)path_point_position(subject->attach) + 32) : &subject->forward;
            b.x = fw->x;
            b.y = fw->y;
            b.z = fw->z;
            game_camera.eye.x = game_camera.eye.x - b.x;
            game_camera.eye.y = game_camera.eye.y - b.y;
            game_camera.eye.z = game_camera.eye.z - b.z;
            camera_cut_pending = 0;
        }
        if (camera_free_look_state) {
            if (ACTOR_HEALTH(controlled_actor) > 0) {
                camera_free_look(camera, subject);
                goto finish;
            }
            camera_free_look_state = 0;
            return;
        }
        camera_eye_position(&a, &game_camera);
        p = SUBJECT_POS(subject);
        d.y = 0.0f;
        a.x = a.x - p->x;
        d.z = a.z - p->z;
        a.y = d.y;
        a.z = d.z;
        camera_vu0_normalize(&a);
        d.x = a.x;
        d.y = a.y;
        d.z = a.z;
        fw = subject->attach ? (RwV3d *)((char *)path_point_position(subject->attach) + 32) : &subject->forward;
        b.x = fw->x;
        b.y = fw->y;
        b.z = fw->z;
        a.y = 0.0f;
        idle = a.y;
        a.x = -b.x;
        a.z = -b.z;
        angle_a = acosf(d.x * a.x + d.y * idle + d.z * a.z);
        if (ACTOR_HEALTH(subject) <= 0) {
            camera_swing = 0;
            camera_idle_time = idle;
        }
        if (camera_last_tracked != camera || camera_last_class == 'I') {
            camera_idle_time = idle;
            camera_cut_distance = w->distance;
            camera_swing = 0;
        }
        if (camera_last_class != 'C' && camera_last_class != 'I') {
            d.x = a.x;
            d.y = a.y;
            d.z = a.z;
        }
        if (camera_last_class == 'I' && !camera_cut_pending) {
            if (w->blend == 0.0f)
                w->blend_used = 1.0f;
            else
                w->blend_used = w->blend;
            if (!(camera_follow_stamp < update_counter - 5))
                w->word42 = w->blend_used * 0.5f;
            else
                w->word42 = 0.0f;
        }
        camera_follow_stamp = update_counter;
        if (camera_cut_pending) {
            camera_cut_pending = 0;
            w->word42 = w->blend;
            w->blend_used = w->blend;
        }
        if (ACTOR_HEALTH(controlled_actor) > 0 && !cinematic_mode_get()) {
            if (!pad_analog_mode) {
                if ((pad_buttons & 3) != 3) {
                    if (pad_buttons & 1) {
                        if (!camera_turn_held || (pad_pressed & 1)) {
                            camera_idle_time = 0.0f;
                            camera_swing = 0;
                            vec_rotate_y_table(&d, -0.0654498488f);
                        }
                    } else if (pad_buttons & 2) {
                        if (!camera_turn_held || (pad_pressed & 2)) {
                            camera_idle_time = 0.0f;
                            camera_swing = 0;
                            vec_rotate_y_table(&d, 0.0654498488f);
                        }
                    } else {
                        camera_turn_held = 0;
                    }
                }
            } else if (camera_turn_held) {
                camera_turn_held = 0;
            } else if (pad_sticks[0] == 0.0f) {
                camera_turn_held = 0;
            } else {
                float turn = -pad_sticks[0];

                camera_idle_time = 0.0f;
                camera_swing = 0;
                vec_rotate_y_table(&d, turn * 5.0f * 0.0174532924f);
            }
        }
        p = SUBJECT_POS(subject);
        moved = !(p->x == subject->last_pos.x && p->y == subject->last_pos.y && p->z == subject->last_pos.z);
        if (moved || pad_right_stick[0] != 0.0f || pad_right_stick[1] != 0.0f || cinematic_mode_get()
            || w->word33 || ACTOR_HEALTH(self) <= 0) {
            camera_idle_time = 0.0f;
            camera_swing = 0;
        } else {
            idle = camera_idle_time;
            if (idle < 3.0f) {
                idle = idle + 0.0333333351f;
                camera_idle_time = idle;
            }
            if (3.0f <= idle) {
                if (0.00872664619f < angle_a)
                    camera_swing = 1;
                else
                    camera_idle_time = 0.0f;
            }
            if (pad_analog_mode) {
                if (pad_buttons & 4) {
                    if (angle_a < 0.5f) {
                        camera_free_look_state = 1;
                    } else {
                        camera_swing = 1;
                        camera_turn_held = 1;
                    }
                }
            } else if ((pad_buttons & 3) == 3) {
                if (angle_a < 0.5f) {
                    camera_free_look_state = 1;
                } else {
                    camera_swing = 1;
                    camera_turn_held = 1;
                }
            }
            if (pad_analog_mode ? pad_sticks[0] == 0.0f : (pad_buttons & 3) == 0) {
                if (2.35619450f < angle_a && camera_cut_distance < w->distance * 0.5f)
                    camera_swing = 1;
            }
        }
        if (camera_swing) {
            if (angle_a <= 0.00872664619f) {
                camera_swing = 0;
                camera_idle_time = 0.0f;
            } else {
                vec2_rotate_toward(&d, &a, angle_a / 3.14159274f * 0.436332315f);
            }
        } else {
            p = SUBJECT_POS(subject);
            moved = !(p->x == subject->last_pos.x && p->y == subject->last_pos.y && p->z == subject->last_pos.z);
            if (moved) {
                angle_b = acosf(a.x * d.x + a.y * d.y + a.z * d.z);
                if (0.0872664601f < angle_b && angle_b < 1.91986215f)
                    vec2_rotate_toward(&d, &a, angle_b / 3.14159274f * 0.139626339f);
            }
        }
        e.x = d.x * w->distance;
        e.y = w->eye_height;
        e.z = d.z * w->distance;
        p = SUBJECT_POS(subject);
        e.x = e.x + p->x;
        e.y = e.y + p->y;
        e.z = e.z + p->z;
        p = SUBJECT_POS(subject);
        lk.x = p->x;
        lk.y = p->y;
        lk.z = p->z;
        lk.y = lk.y + w->look_height;
        if (camera_last_tracked == camera)
            camera_follow_distance(camera, &lk, &e, &d);
        else
            camera_follow_probe(&lk, &e, &e, 0);
        self->pos.x = e.x;
        self->pos.y = e.y;
        self->pos.z = e.z;
        self->flags |= ACTOR_MOVED;
        if (world_sections[w->forced_section].name[0] == 0)
            w->forced_section = world_section_at_fn(&e, -1);
        camera_apply(camera, &lk, 0, 0);
        vec_rotate_y_table(&d, camera_turn_angle);
        break;
    }
    case 'F':
        if (!camera_spline_f_started)
            camera_spline_f_started = 1;
        camera_look_point(self, subject, 17, &look);
        {
            float here = vec3_distance_squared(SUBJECT_POS(self), &look);

            if (w->distance * w->distance < here || camera_last_tracked != camera) {
                RwV3d spline_point;

                camera_spline_start = path_spline_nearest(&spline_point, &look, w->spline, &camera_spline_f_point,
                                                          w->distance, camera_spline_start);
                self->pos.x = spline_point.x;
                self->pos.y = spline_point.y;
                self->pos.z = spline_point.z;
                self->flags |= ACTOR_MOVED;
            }
        }
        spline_side_camera(camera, subject, &look, &camera_spline_f_point, 0);
        break;
    case 'E': {
        RwV3d spline_point;

        if (!camera_spline_e_started)
            camera_spline_e_started = 1;
        camera_look_point(self, subject, 17, &look);
        camera_spline_start = path_spline_nearest(&spline_point, &look, w->spline, &camera_spline_e_point,
                                                  w->distance, camera_spline_start);
        self->pos.x = spline_point.x;
        self->pos.y = spline_point.y;
        self->pos.z = spline_point.z;
        self->flags |= ACTOR_MOVED;
        spline_side_camera(camera, subject, &look, &camera_spline_e_point, 1);
        break;
    }
    case 'G':
        camera_look_point(self, subject, 17, &look);
        {
            RwV3d walk;

            path_spline_walk(&walk, w->spline, &w->word41, &w->walk_time);
            self->pos.x = walk.x;
            self->pos.y = walk.y;
            self->pos.z = walk.z;
            self->flags |= ACTOR_MOVED;
        }
        if (w->look_mode == 2)
            camera_apply(camera, 0, SUBJECT_ROWS(self), 0);
        else
            camera_apply(camera, &look, 0, 0);
        break;
    case 'H':
        camera_look_point(self, subject, 17, &look);
        {
            RwV3d walk;

            if (!path_spline_walk(&walk, w->spline, &w->word41, &w->word42)) {
                trigger_set(w->flag_out, 1);
                w->flag_a = 255;
                w->flag_b = 255;
                cinematic_mode_set(2);
                break;
            }
            self->pos.x = walk.x;
            self->pos.y = walk.y;
            self->pos.z = walk.z;
            self->flags |= ACTOR_MOVED;
        }
        if (w->look_mode == 2)
            camera_apply(camera, 0, SUBJECT_ROWS(self), 0);
        else
            camera_apply(camera, &look, 0, 0);
        break;
    case 'J': {
        RwV3d off;
        RwV3d *fw;
        float scale = __builtin_fabsf(w->distance);

        fw = subject->attach ? (RwV3d *)((char *)path_point_position(subject->attach) + 32) : &subject->forward;
        off.x = fw->x;
        off.y = fw->y;
        off.z = fw->z;
        off.x = scale * off.x;
        off.y = scale * off.y;
        off.z = scale * off.z;
        if (actor_joint_world_position(subject, w->joint, &look)) {
            look.x = look.x + off.x;
            look.y = look.y + off.y;
            look.z = look.z + off.z;
        } else {
            look.x = off.x;
            look.z = off.z;
            look.y = 1.7f;
            p = SUBJECT_POS(subject);
            look.x = look.x + p->x;
            look.y = look.y + p->y;
            look.z = look.z + p->z;
        }
        look.y = look.y + w->joint_offset_y;
        look.x = look.x + w->joint_offset_x;
        self->pos.x = look.x;
        self->pos.y = look.y;
        self->pos.z = look.z;
        self->flags |= ACTOR_MOVED;
        if (0.0f < w->distance) {
            look.x = look.x - off.x;
            look.y = look.y - off.y;
            look.z = look.z - off.z;
        } else {
            look.x = look.x + off.x;
            look.y = look.y + off.y;
            look.z = look.z + off.z;
        }
        camera_apply(camera, &look, 0, 0);
        break;
    }
    case 'I': {
        RwV3d *ld = (RwV3d *)lockon_move_vector;
        RwV3d subj, campos, tvec, r, eye, p1, lk, up, dir, ecopy, aimpt, aim;
        RwMatrix m;
        Actor *target;
        float saved_view, base_y;
        int saved_section, blocked, c;

        camera_lockon_stamp = update_counter;
        if (w->class_id == 'I')
            target = actor_by_decl_index(w->lock_decl);
        else
            target = ((Player *)subject)->target;
        if (ld->x == 0.0f && ld->y == 0.0f && ld->z == 0.0f) {
            camera_forward_vector(&aim, &game_camera);
            aim.y = 0.0f;
            camera_vu0_normalize(&aim);
            ld->x = aim.x;
            ld->z = aim.z;
            ld->y = aim.y;
        }
        p = SUBJECT_POS(subject);
        subj.x = p->x;
        subj.y = p->y;
        subj.z = p->z;
        blocked = 1;
        p = SUBJECT_POS(self);
        campos.x = p->x;
        campos.y = p->y;
        campos.z = p->z;
        saved_section = w->forced_section;
        saved_view = w->view_window;
        if (w->class_id == 'I')
            w->blend_used = 0.119999997f;
        else
            w->blend_used = 0.649999976f;
        if (target) {
            float half, scaled, dist, dist_eye;

            p = SUBJECT_POS(target);
            tvec.x = p->x - subj.x;
            p = SUBJECT_POS(target);
            tvec.z = p->z - subj.z;
            tvec.y = 0.0f;
            matrix_identity(&m);
            ecopy.x = ld->x;
            ecopy.y = ld->y;
            ecopy.z = ld->z;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            actor_face_direction(&m, &ecopy, &up);
            matrix_invert_rotation(&m);
            vec3_mul_matrix(&r, &m, &tvec);
            r.y = 0.0f;
            half = r.x * 0.5f;
            scaled = __builtin_fabsf(r.x) * 0.5f;
            base_y = subj.y + half * r.y;
            p1.x = subj.x + half * ld->z;
            p1.z = subj.z + half * -ld->x;
            p1.y = base_y + 1.61500001f;
            dist = (scaled + 2.75f) - (r.z - 1.0f);
            if (!(2.75f < dist))
                dist = 2.75f;
            lk.x = p1.x;
            lk.y = p1.y + 0.5f;
            lk.z = p1.z;
            eye.x = p1.x + dist * -ld->x;
            eye.y = base_y + dist * -ld->y + 3.25f;
            eye.z = p1.z + dist * -ld->z;
            camera_follow_probe(&lk, &eye, &eye, (RwV3d *)1);   /* its last argument is a flag */
            actor_segment_query(0, &lk, &eye, &eye, 108, 2.75f);
            self->pos.x = eye.x;
            self->pos.y = eye.y;
            self->pos.z = eye.z;
            self->flags |= ACTOR_MOVED;
            dist_eye = vu0_distance(&eye, &p1);
            matrix_identity(&m);
            dir.x = p1.x - eye.x;
            dir.y = p1.y - eye.y;
            dir.z = p1.z - eye.z;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            actor_matrix_look_along(&m, &dir, &up);
            matrix_invert_rotation(&m);
            vec3_mul_matrix(&r, &m, &tvec);
            r.y = 0.0f;
            p = SUBJECT_POS(subject);
            dir.x = p->x;
            dir.y = p->y + 1.70000005f;
            dir.z = p->z;
            ecopy.x = eye.x;
            ecopy.y = eye.y;
            ecopy.z = eye.z;
            collision_line_test(&dir, &ecopy, &ecopy, 0);
            if (ecopy.x == eye.x && ecopy.y == eye.y && ecopy.z == eye.z) {
                float across = __builtin_fabsf(r.x);

                if (across * 0.5f <= dist_eye && across <= 6.0f) {
                    if (__builtin_fabsf(r.z) <= 7.0f) {
                        blocked = 0;
                    } else {
                        RwV3d *fw = subject->attach ? (RwV3d *)((char *)path_point_position(subject->attach) + 32)
                                                    : &subject->forward;

                        aim.x = fw->x;
                        aim.y = fw->y;
                        aim.z = fw->z;
                        if (0.0f < ld->x * aim.x + ld->y * aim.y + ld->z * aim.z)
                            blocked = 0;
                    }
                }
            }
            ecopy.x = eye.x;
            ecopy.y = eye.y;
            ecopy.z = eye.z;
            actor_send_message(target, self, MSG_AIM_POINT, (int)&aimpt, 0);
            if (collision_line_test(&aimpt, &ecopy, &ecopy, 0))
                blocked = 1;
        }
        c = camera_lockon_blocked;
        if (c == 0 && blocked) {
            c = 1;
            camera_lockon_blocked = 1;
        }
        if ((unsigned int)(c - 1) < 9) {
            c = c + 1;
            blocked = 1;
            camera_lockon_blocked = c;
        }
        if (!(c < 10))
            camera_lockon_blocked = 0;
        if (!blocked) {
            if (camera_lockon_held == 1)
                w->word42 = 0.0f;
            camera_lockon_held = 0;
        } else {
            p = SUBJECT_POS(subject);
            eye.x = p->x;
            base_y = p->y;
            eye.z = p->z;
            p1.x = eye.x;
            p1.y = base_y + 1.61500001f;
            p1.z = eye.z;
            lk.x = eye.x;
            lk.y = p1.y + 0.5f;
            lk.z = eye.z;
            eye.y = base_y + -ld->y * 2.75f + 3.25f;
            eye.x = eye.x + -ld->x * 2.75f;
            eye.z = eye.z + -ld->z * 2.75f;
            camera_follow_probe(&lk, &eye, &eye, (RwV3d *)1);   /* its last argument is a flag */
            actor_segment_query(0, &lk, &eye, &eye, 108, 2.75f);
            if (camera_lockon_held == 0)
                w->word42 = 0.0f;
            camera_lockon_held = 1;
            if (target) {
                RwV3d *there = SUBJECT_POS(target);
                RwV3d *here = SUBJECT_POS(subject);

                tvec.x = there->x - here->x;
                tvec.z = there->z - here->z;
                tvec.y = there->y - here->y;
                camera_vu0_normalize(&tvec);
                aim.x = tvec.x;
                aim.y = tvec.y;
                aim.z = tvec.z;
            } else {
                RwV3d *fw = subject->attach ? (RwV3d *)((char *)path_point_position(subject->attach) + 32)
                                            : &subject->forward;

                aim.x = fw->x;
                aim.y = fw->y;
                aim.z = fw->z;
            }
            if (!camera_lockon_frozen)
                vec2_rotate_toward(ld, &aim, 0.150000006f);
        }
        lk.x = p1.x;
        lk.y = p1.y + 0.5f;
        lk.z = p1.z;
        w->view_window = 90.0f;
        self->pos.x = eye.x;
        self->pos.y = eye.y;
        self->pos.z = eye.z;
        self->flags |= ACTOR_MOVED;
        if (camera_last_class != 'I' || target != camera_lockon_target)
            w->word42 = 0.0f;
        if (camera_lockon_update < update_counter - 1)
            camera_lockon_countdown = 0;
        c = camera_lockon_countdown;
        camera_lockon_update = update_counter;
        camera_cut_pending = 0;
        if (c != 0 || vu0_distance(SUBJECT_POS(self), &lk) < 0.25f) {
            camera_cut_pending = 1;
            if (camera_lockon_countdown > 0) {
                camera_lockon_countdown = camera_lockon_countdown - 1;
            } else {
                camera_lockon_countdown = 8;
                w->word42 = 0.0f;
            }
            p = SUBJECT_POS(subject);
            self->pos.x = p->x;
            self->flags |= ACTOR_MOVED;
            self->pos.y = eye.y;
            self->pos.z = p->z;
            if (target) {
                p = SUBJECT_POS(target);
                lk.x = p->x;
                lk.y = p->y;
                lk.z = p->z;
            } else {
                RwV3d *fw = subject->attach ? (RwV3d *)((char *)path_point_position(subject->attach) + 32)
                                            : &subject->forward;

                lk.x = lk.x + fw->x;
                lk.y = lk.y + fw->y;
                lk.z = lk.z + fw->z;
            }
            w->blend_used = 0.349999994f;
        }
        if (world_sections[w->forced_section].name[0] == 0)
            w->forced_section = world_section_at_fn(&lk, -1);
        if (scope_camera_restored) {
            scope_camera_restored = 0;
            w->word42 = w->blend;
            w->blend_used = w->blend;
        }
        camera_apply(camera, &lk, 0, 0);
        self->pos.x = campos.x;
        self->pos.y = campos.y;
        self->pos.z = campos.z;
        self->flags |= ACTOR_MOVED;
        camera_lockon_target = target;
        w->view_window = saved_view;
        w->forced_section = saved_section;
        break;
    }
    default:
        break;
    }
finish:
    camera_last_class = cls;
    camera_last_tracked = camera;
    if (!w->fog_zone)
        return;
    {
        RwV3d eye, forward, ahead, start;
        float distance, near_fog, far_fog;
        unsigned int colour;

        camera_eye_position(&eye, &game_camera);
        camera_forward_vector(&forward, &game_camera);
        ahead.x = eye.x + forward.x * 10.0f;
        ahead.y = w->start_pos.y;
        ahead.z = eye.z + forward.z * 10.0f;
        start.x = w->start_pos.x;
        start.y = w->start_pos.y;
        start.z = w->start_pos.z;
        distance = vu0_distance(&ahead, &start);
        if (distance < w->fog_zone_near) {
            colour = w->fog_colour;
            far_fog = w->fog_far;
            near_fog = w->fog_near;
        } else if (w->fog_zone_far < distance) {
            colour = w->fog_end_colour;
            far_fog = w->fog_end_far;
            near_fog = w->fog_end_near;
        } else {
            float t = (distance - w->fog_zone_near) / (w->fog_zone_far - w->fog_zone_near);
            unsigned int a = w->fog_colour, b = w->fog_end_colour;
            unsigned int red, green, blue;

            near_fog = (1.0f - t) * w->fog_near + t * w->fog_end_near;
            far_fog = (1.0f - t) * w->fog_far + t * w->fog_end_far;
            red = (int)((float)(a & 0xff) * (1.0f - t) + (float)(b & 0xff) * t);
            green = (int)((float)((a & 0xff00) >> 8) * (1.0f - t) + (float)((b & 0xff00) >> 8) * t);
            blue = (int)((float)((a & 0xff0000) >> 16) * (1.0f - t) + (float)((b & 0xff0000) >> 16) * t);
            colour = (red & 0xff) + ((green & 0xff) << 8) + ((blue & 0xff) << 16);
        }
        fog_set_range(near_fog, far_fog);
        fog_set_colour(colour);
    }
}
