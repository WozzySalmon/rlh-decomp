/* camera_track 0x111908: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is built as C++
 * with every vector in a slot of its own, and path_spline_nearest takes the tangent last).
 * The scene camera's tracking, run each update for the camera in force. Its class (word 3, '@'..'J'; 'I' while the
 * combat override is on) picks how it is placed: '@' and 'D' look at the subject from where they stand, 'A' sits at
 * the subject looking back, 'B' keeps its own rows, 'C' follows the subject (eased, swung round by the shoulder
 * buttons, free look), 'E' / 'F' ride a spline beside the subject, 'G' / 'H' walk a spline, 'I' locks on to a
 * target, 'J' hangs from a joint. A scope or guided view releases every scene camera instead. The end records the
 * class and blends the fog by the distance from the camera's start.
 *
 * Built as C++ (inferred: the original's language). What its shape needed, each verified by match_check:
 * - every vector a 16-byte slot of its own, worked on by small inline helpers that take pointers; the slots' order
 *   is the order of the declarations, so some blocks below exist only to end a vector's life where the original
 *   does;
 * - the actor's flags as an enumeration (mark_moved): as a plain int the compiler moves their load ahead of the
 *   position's stores;
 * - level_offset taking the actor, not its position: the point's address is then kept over the call that finds the
 *   position;
 * - the shoulder buttons' chain of tests, and the fog's three assignments, in the order written here;
 * - path_spline_nearest's tangent as its last argument (camera_track.h). */
#define BUILT_AS_CXX
#include "camera_track.h"
#include "camera_blend.h"
#include "attach.h"
#include "chase.h"
#include "gameplay.h"
#include "input.h"
#include "path.h"
#include "player.h"
#include "screen.h"
#include "sound.h"
#include "system.h"
#include "water.h"
#include "weapon.h"
#include "world.h"
#include "collision.h"

/* the original reaches these gp-relative: this file's own data (OWN) */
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

/* The way the lock-on camera looks along, kept between updates. */
#define LOCKON_DIRECTION ((RwV3d *)lockon_move_vector)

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

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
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

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *a, float k)
{
    float x = k * a->x;
    float y = k * a->y;
    float z = k * a->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *a)
{
    dst->x = -a->x;
    dst->y = -a->y;
    dst->z = -a->z;
}

static __inline__ float dot_vec3(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void cross_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

#define SUBJECT_POS(a)  ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)
/* the rows of an actor's matrix (right, up, forward, position), or of its path point's */
#define SUBJECT_ROWS(a) ((a)->attach ? (RwMatrix *)path_point_position((a)->attach) : (RwMatrix *)&(a)->right)

/* a += b, one part at a time. */
static __inline__ void add_to_vec3(RwV3d *a, RwV3d *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static __inline__ int same_vec3(RwV3d *a, RwV3d *b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

/* The actor's flags are an enumeration here (verified: as a plain int the compiler moves their load ahead of the
 * position's stores; the original's load comes after two of them). */
typedef enum ActorFlagSet { ACTOR_FLAG_MOVED = ACTOR_MOVED } ActorFlagSet;

static __inline__ void mark_moved(Actor *a)
{
    *(ActorFlagSet *)&a->flags = (ActorFlagSet)(*(ActorFlagSet *)&a->flags | ACTOR_FLAG_MOVED);
}

static __inline__ void set_position(Actor *a, RwV3d *p)
{
    copy_vec3(&a->pos, p);
    mark_moved(a);
}

/* o = p as seen from the actor, on the level. */
static __inline__ void level_offset(RwV3d *o, RwV3d *p, Actor *from)
{
    sub_vec3(o, p, SUBJECT_POS(from));
    o->y = 0.0f;
}

/* o = the up or the forward axis of the actor's matrix, or of its path point's. */
static __inline__ void actor_up(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->up);
    else
        copy_vec3(o, &a->up);
}

static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    PaddedVec a;
    PaddedVec b;

    copy_vec3(&a.v, p);
    copy_vec3(&b.v, q);
    return vec3_distance_inline(&a.v, &b.v);
}

/* The inverse of a rotation matrix with a position: the three rows transposed, the position turned into the new
 * frame and negated (verified). */
static __inline__ void matrix_invert_rotation(RwMatrix *m)
{
    PaddedVec row_x;
    PaddedVec row_y;
    PaddedVec row_z;
    PaddedVec moved;

    set_vec3(&row_x.v, m->right.x, m->up.x, m->at.x);
    set_vec3(&row_y.v, m->right.y, m->up.y, m->at.y);
    set_vec3(&row_z.v, m->right.z, m->up.z, m->at.z);
    {
        PaddedVec sum;
        PaddedVec part;
        PaddedVec by_x;
        PaddedVec by_y;
        PaddedVec by_z;

        scale_vec3(&by_x.v, &row_x.v, m->pos.x);
        scale_vec3(&by_y.v, &row_y.v, m->pos.y);
        add_vec3(&part.v, &by_x.v, &by_y.v);
        scale_vec3(&by_z.v, &row_z.v, m->pos.z);
        add_vec3(&sum.v, &part.v, &by_z.v);
        neg_vec3(&moved.v, &sum.v);
    }
    copy_vec3(&m->right, &row_x.v);
    copy_vec3(&m->up, &row_y.v);
    copy_vec3(&m->at, &row_z.v);
    copy_vec3(&m->pos, &moved.v);
    ((float *)m)[3] = 0.0f;
    ((float *)m)[7] = 0.0f;
    ((float *)m)[11] = 0.0f;
    ((float *)m)[15] = 1.0f;
}

void camera_track(CameraActor *camera)
{
    Actor *self = &camera->actor;
    CameraWords *w = &camera->words;
    Actor *subject;
    int cls;
    PaddedVec look;    /* what the camera looks at */
    PaddedVec point;   /* a point of the camera's spline */

    camera_focus_reset_done = 0;
    if (scope_camera_restored && !player_aim_flag_730) {
        scope_camera_restored = 0;
        w->blend_time = w->blend_used = w->blend;
    }
    if (self->type != 'C')
        camera_free_look_state = 0;
    if (!camera_scene_suspended && !scope_view_active && !player_scope_pending_end) {
        subject = camera_follow_target();
        cls = w->class_id;
        if (player_aim_flag_730) {
            cls = 'I';
            if (camera_last_class != 'I')
                player_empty_hook((struct Player *)controlled_actor);
        } else if (camera_last_class == 'I') {
            w->blend_time = w->blend;
            w->blend_used = 0.0f;
        }
        switch (cls) {
        case 'D': {
            RwV3d *mine = SUBJECT_POS(self);
            RwV3d *theirs = SUBJECT_POS(subject);

            if (mine->y < theirs->y) {
                if (camera == scene_camera_release)
                    scene_camera_release = 0;
                break;
            }
            if (scene_camera_release) {
                float here = vec3_distance_squared(SUBJECT_POS(self), SUBJECT_POS(subject));
                float there = vec3_distance_squared(SUBJECT_POS(&scene_camera_release->actor), SUBJECT_POS(subject));

                if (there < here)
                    break;
            }
            if (!actor_sight_line(self, subject))
                break;
            if (scene_camera_current) {
                scene_camera_release = camera;
                break;
            }
            if (camera != scene_camera_release) {
                scene_camera_release = camera;
                camera_setup(camera);
            }
        }
            /* fall through */
        case '@':
            camera_look_point(self, subject, 17, &look.v);
            camera_apply(camera, &look.v, 0, 0);
            break;
        case 'A': {
            PaddedVec saved_pos;
            int saved_section;

            copy_vec3(&saved_pos.v, SUBJECT_POS(self));
            saved_section = w->forced_section;
            if (cls == w->class_id) {
                self->pos.x = SUBJECT_POS(subject)->x;
                mark_moved(self);
                self->pos.z = SUBJECT_POS(subject)->z;
                mark_moved(self);
            } else {
                PaddedVec place;
                PaddedVec lift;

                copy_vec3(&place.v, SUBJECT_POS(subject));
                {
                    PaddedVec high;
                    PaddedVec up;
                    PaddedVec ahead;
                    PaddedVec forward;

                    actor_up(&up.v, subject);
                    scale_vec3(&high.v, &up.v, 1.7f);
                    actor_forward(&forward.v, subject);
                    scale_vec3(&ahead.v, &forward.v, 0.4f);
                    add_vec3(&lift.v, &high.v, &ahead.v);
                }
                add_vec3(&place.v, &place.v, &lift.v);
                set_position(self, &place.v);
                w->forced_section = -1;
            }
            {
                AlignedMatrix m;
                PaddedVec back;

                m = *(AlignedMatrix *)SUBJECT_ROWS(subject);
                neg_vec3(&m.m.right, &m.m.right);
                neg_vec3(&back.v, &m.m.at);
                copy_vec3(&m.m.at, &back.v);
                camera_apply(camera, 0, &m.m, 0);
            }
            if (cls != w->class_id) {
                set_position(self, &saved_pos.v);
                w->forced_section = saved_section;
            }
            break;
        }
        case 'B': {
            AlignedMatrix m;

            m = *(AlignedMatrix *)SUBJECT_ROWS(self);
            camera_apply(camera, 0, &m.m, 0);
            break;
        }
        case 'C': {
            if (camera_cut_pending) {
                PaddedVec back;
                PaddedVec forward;

                actor_forward(&forward.v, subject);
                neg_vec3(&back.v, &forward.v);
                add_vec3(&game_camera.eye, &game_camera.eye, &back.v);
                camera_cut_pending = 0;
            }
            if (camera_free_look_state) {
                if (ACTOR_HEALTH(controlled_actor) <= 0) {
                    camera_free_look_state = 0;
                    return;
                }
                camera_free_look(camera, subject);
                break;
            }
            {
                PaddedVec d;
                float angle_a, angle_b;

                {
                    PaddedVec eye;

                    camera_eye_position(&eye.v, &game_camera);
                    level_offset(&d.v, &eye.v, subject);
                }
                vec3_normalize_inline(&d.v);
                {
                    PaddedVec a;

                    {
                        PaddedVec forward;

                        actor_forward(&forward.v, subject);
                        neg_vec3(&a.v, &forward.v);
                        a.v.y = 0.0f;
                    }
                    angle_a = acosf(d.v.x * a.v.x + d.v.y * a.v.y + d.v.z * a.v.z);
                    if (ACTOR_HEALTH(subject) <= 0) {
                        camera_swing = 0;
                        camera_idle_time = 0.0f;
                    }
                    if (camera_last_tracked != camera || camera_last_class == 'I') {
                        camera_idle_time = 0.0f;
                        camera_cut_distance = w->distance;
                        camera_swing = 0;
                    }
                    if (camera_last_class != 'C' && camera_last_class != 'I')
                        copy_vec3(&d.v, &a.v);
                    if (camera_last_class == 'I' && !camera_cut_pending) {
                        if (w->blend == 0.0f)
                            w->blend_used = 1.0f;
                        else
                            w->blend_used = w->blend;
                        if (camera_follow_stamp < update_counter - 5)
                            w->blend_time = 0.0f;
                        else
                            w->blend_time = w->blend_used * 0.5f;
                    }
                    camera_follow_stamp = update_counter;
                    if (camera_cut_pending) {
                        camera_cut_pending = 0;
                        w->blend_time = w->blend_used = w->blend;
                    }
                    if (ACTOR_HEALTH(controlled_actor) > 0 && !cinematic_mode_get()) {
                        if (!pad_analog_mode && (PAD_PORT0_WIDE->buttons.wide & 3) == 3) {
                            /* both shoulder buttons: no turn */
                        } else if (pad_analog_mode) {
                            if (!camera_turn_held && pad_sticks[0] != 0.0f) {
                                camera_idle_time = 0.0f;
                                camera_swing = 0;
                                vec_rotate_y_table(&d.v, -pad_sticks[0] * 5.0f * 0.0174532924f);
                            } else {
                                camera_turn_held = 0;
                            }
                        } else if (PAD_PORT0_WIDE->buttons.word & 1) {
                            if (!camera_turn_held || (pad_ports[0].pressed & 1)) {
                                camera_idle_time = 0.0f;
                                camera_swing = 0;
                                vec_rotate_y_table(&d.v, -0.0654498488f);
                            }
                        } else if (PAD_PORT0_WIDE->buttons.word & 2) {
                            if (!camera_turn_held || (pad_ports[0].pressed & 2)) {
                                camera_idle_time = 0.0f;
                                camera_swing = 0;
                                vec_rotate_y_table(&d.v, 0.0654498488f);
                            }
                        } else {
                            camera_turn_held = 0;
                        }
                    }
                    if (same_vec3(SUBJECT_POS(subject), &subject->last_pos) && PAD_PORT0_WIDE->right_stick[0] == 0.0f
                        && PAD_PORT0_WIDE->right_stick[1] == 0.0f && !cinematic_mode_get() && !w->no_recentre
                        && ACTOR_HEALTH(self) > 0) {
                        if (camera_idle_time < 3.0f)
                            camera_idle_time += 0.0333333351f;
                        if (3.0f <= camera_idle_time) {
                            if (0.00872664619f < angle_a)
                                camera_swing = 1;
                            else
                                camera_idle_time = 0.0f;
                        }
                        if (pad_analog_mode) {
                            if (PAD_PORT0_WIDE->buttons.word & 4) {
                                if (angle_a < 0.5f) {
                                    camera_free_look_state = 1;
                                } else {
                                    camera_turn_held = 1;
                                    camera_swing = 1;
                                }
                            }
                        } else if ((PAD_PORT0_WIDE->buttons.wide & 3) == 3) {
                            if (angle_a < 0.5f) {
                                camera_free_look_state = 1;
                            } else {
                                camera_turn_held = 1;
                                camera_swing = 1;
                            }
                        }
                        if (pad_analog_mode ? PAD_PORT0_WIDE->left_stick[0] != 0.0f
                            : (PAD_PORT0_WIDE->buttons.wide & 3) != 0) {
                            /* being turned by hand: leave it */
                        } else {
                            if (2.35619450f < angle_a && camera_cut_distance < w->distance * 0.5f)
                                camera_swing = 1;
                        }
                    } else {
                        camera_idle_time = 0.0f;
                        camera_swing = 0;
                    }
                    if (camera_swing) {
                        if (angle_a <= 0.00872664619f) {
                            camera_swing = 0;
                            camera_idle_time = 0.0f;
                        } else {
                            vec2_rotate_toward(&d.v, &a.v, angle_a / 3.14159274f * 0.436332315f);
                        }
                    } else if (!same_vec3(SUBJECT_POS(subject), &subject->last_pos)) {
                        angle_b = acosf(a.v.x * d.v.x + a.v.y * d.v.y + a.v.z * d.v.z);
                        if (0.0872664601f < angle_b && angle_b < 1.91986215f)
                            vec2_rotate_toward(&d.v, &a.v, angle_b / 3.14159274f * 0.139626339f);
                    }
                    {
                        PaddedVec eye;
                        PaddedVec wanted;
                        PaddedVec look_at;

                        set_vec3(&eye.v, d.v.x * w->distance, w->eye_height, d.v.z * w->distance);
                        add_to_vec3(&eye.v, SUBJECT_POS(subject));
                        copy_vec3(&wanted.v, &eye.v);
                        copy_vec3(&look_at.v, SUBJECT_POS(subject));
                        look_at.v.y += w->look_height;
                        if (camera_last_tracked == camera)
                            camera_follow_distance(camera, &look_at.v, &eye.v, &d.v);
                        else
                            camera_follow_probe(&look_at.v, &eye.v, &eye.v, 0);
                        set_position(self, &eye.v);
                        if (world_sections[w->forced_section].name[0] == 0)
                            w->forced_section = world_section_at_fn(&eye.v, -1);
                        camera_apply(camera, &look_at.v, 0, 0);
                    }
                    vec_rotate_y_table(&d.v, camera_turn_angle);
                }
            }
            break;
        }
        case 'F': {
            PaddedVec target;
            int side;

            if (!camera_spline_f_started)
                camera_spline_f_started = 1;
            camera_look_point(self, subject, 17, &look.v);
            {
                float here = vec3_distance_squared(SUBJECT_POS(self), &look.v);

                if (w->distance * w->distance < here || camera_last_tracked != camera) {
                    camera_spline_start = path_spline_nearest(&point.v, &look.v, w->spline, w->distance,
                                                              camera_spline_start, &camera_spline_f_point);
                    set_position(self, &point.v);
                }
            }
            if (pad_pressed & 1) {
                if (!cinematic_mode_get() && !w->no_recentre) {
                    PaddedVec toward;
                    PaddedVec ahead;

                    copy_vec3(&toward.v, SUBJECT_POS(self));
                    camera_focus_reset(1);
                    camera_spline_start =
                        camera_path_end_toward(&toward.v, (camera_forward_vector(&ahead.v, &game_camera), &ahead.v),
                                               w->spline, camera_spline_start);
                    camera_spline_start = path_spline_nearest(&point.v, &look.v, w->spline,
                                                              w->distance * 0.5f + 0.5f, camera_spline_start,
                                                              &camera_spline_f_point);
                    set_position(self, &point.v);
                    camera_look_point(self, subject, 17, &look.v);
                    w->blend_used = 0.0f;
                    camera_focus_reset_done = 1;
                    camera_lag_distance = 0.0f;
                }
            }
            if (w->look_mode == 2) {
                camera_apply(camera, 0, SUBJECT_ROWS(self), camera_lag_distance != 0.0f);
            } else if (w->look_mode == 1 || w->look_mode == 4) {
                PaddedVec offset;
                PaddedVec aim;

                copy_vec3(&target.v, SUBJECT_POS(self));
                sub_vec3(&offset.v, &look.v, &target.v);
                if (0.0f < dot_vec3(&offset.v, &camera_spline_f_point)) {
                    side = 1;
                    add_vec3(&target.v, &target.v, &camera_spline_f_point);
                } else {
                    side = -1;
                    sub_vec3(&target.v, &target.v, &camera_spline_f_point);
                }
                if (side != camera_spline_side && !camera_focus_reset_done) {
                    camera_focus_reset_done = 1;
                    camera_focus_reset(0);
                }
                camera_spline_side = side;
                if (w->look_mode == 4) {
                    PaddedVec to_target;
                    float angle;

                    level_offset(&to_target.v, &target.v, self);
                    vec3_normalize_inline(&to_target.v);
                    {
                        PaddedVec to_look;

                        level_offset(&to_look.v, &look.v, self);
                        vec3_normalize_inline(&to_look.v);
                        angle = acosf(dot_vec3(&to_target.v, &to_look.v)) * 57.2957764f;
                        if (30.0f < angle)
                            angle = 30.0f;
                        if (0.0f <= to_target.v.x * to_look.v.z - to_target.v.z * to_look.v.x)
                            angle = 360.0f - angle;
                        if (0.0f < angle) {
                            AlignedMatrix m;

                            matrix_identity(&m.m);
                            angle *= 0.017453292f;
                            matrix_turn_y(&m.m, &m.m, (int)(angle * 2048.0f / 6.2831855f));
                            vec3_mul_matrix(&aim.v, &m.m, &to_target.v);
                        } else {
                            copy_vec3(&aim.v, &to_target.v);
                        }
                    }
                    add_to_vec3(&aim.v, SUBJECT_POS(self));
                } else {
                    copy_vec3(&aim.v, &target.v);
                }
                camera_apply(camera, &aim.v, 0, camera_lag_distance != 0.0f);
            } else if (w->look_mode == 3) {
                PaddedVec offset;
                PaddedVec across;
                float along, length;

                copy_vec3(&target.v, SUBJECT_POS(self));
                sub_vec3(&offset.v, &look.v, &target.v);
                cross_vec3(&across.v, &camera_spline_f_point, &offset.v);
                across.v.y = 0.0f;
                along = dot_vec3(&offset.v, &across.v);
                length = vec3_length_inline(&across.v);
                across.v.x *= cos_table[(int)(w->spline_angle * 2048.0f / 360.0f) & TURN_MASK];
                across.v.z *= cos_table[(int)(w->spline_angle * 2048.0f / 360.0f) & TURN_MASK];
                if (0.0f < along) {
                    side = 1;
                    add_vec3(&target.v, &target.v, &across.v);
                } else {
                    side = -1;
                    sub_vec3(&target.v, &target.v, &across.v);
                }
                if (side != camera_spline_side) {
                    camera_focus_reset(0);
                    camera_focus_reset_done = 1;
                }
                camera_spline_side = side;
                across.v.y = sin_table[(int)(w->spline_angle * 2048.0f / 360.0f) & TURN_MASK] * length;
                camera_apply(camera, &target.v, 0, camera_lag_distance != 0.0f);
            } else {
                camera_apply(camera, &look.v, 0, camera_lag_distance != 0.0f);
            }
            camera_lag_distance = vec3_distance_squared(SUBJECT_POS(self), &look.v);
            break;
        }
        case 'E': {
            PaddedVec target;
            int side;

            if (!camera_spline_e_started)
                camera_spline_e_started = 1;
            camera_look_point(self, subject, 17, &look.v);
            camera_spline_start = path_spline_nearest(&point.v, &look.v, w->spline, w->distance,
                                                      camera_spline_start, &camera_spline_e_point);
            set_position(self, &point.v);
            if (pad_pressed & 1) {
                if (!cinematic_mode_get() && !w->no_recentre && ACTOR_HEALTH(controlled_actor) > 0) {
                    PaddedVec toward;
                    PaddedVec ahead;

                    copy_vec3(&toward.v, SUBJECT_POS(self));
                    camera_focus_reset(1);
                    camera_spline_start =
                        camera_path_end_toward(&toward.v, (camera_forward_vector(&ahead.v, &game_camera), &ahead.v),
                                               w->spline, camera_spline_start);
                    camera_spline_start = path_spline_nearest(&point.v, &look.v, w->spline,
                                                              w->distance * 0.5f + 0.5f, camera_spline_start,
                                                              &camera_spline_e_point);
                    set_position(self, &point.v);
                    camera_look_point(self, subject, 17, &look.v);
                    w->blend_used = 0.0f;
                    camera_focus_reset_done = 1;
                    camera_lag_distance = 0.0f;
                }
            }
            if (w->look_mode == 2) {
                camera_apply(camera, 0, SUBJECT_ROWS(self), camera_lag_distance != 0.0f);
            } else if (w->look_mode == 1 || w->look_mode == 4) {
                PaddedVec offset;
                PaddedVec aim;

                copy_vec3(&target.v, SUBJECT_POS(self));
                sub_vec3(&offset.v, &look.v, &target.v);
                if (0.0f < dot_vec3(&offset.v, &camera_spline_e_point)) {
                    side = 1;
                    add_vec3(&target.v, &target.v, &camera_spline_e_point);
                } else {
                    side = -1;
                    sub_vec3(&target.v, &target.v, &camera_spline_e_point);
                }
                if (side != camera_spline_side && !camera_focus_reset_done) {
                    camera_focus_reset_done = 1;
                    camera_focus_reset(0);
                }
                camera_spline_side = side;
                if (w->look_mode == 4) {
                    PaddedVec to_target;
                    float angle;

                    level_offset(&to_target.v, &target.v, self);
                    vec3_normalize_inline(&to_target.v);
                    {
                        PaddedVec to_look;

                        level_offset(&to_look.v, &look.v, self);
                        vec3_normalize_inline(&to_look.v);
                        angle = acosf(dot_vec3(&to_target.v, &to_look.v)) * 57.2957764f;
                        if (30.0f < angle)
                            angle = 30.0f;
                        if (0.0f <= to_target.v.x * to_look.v.z - to_target.v.z * to_look.v.x)
                            angle = 360.0f - angle;
                        if (0.0f < angle) {
                            AlignedMatrix m;

                            matrix_identity(&m.m);
                            angle *= 0.017453292f;
                            matrix_turn_y(&m.m, &m.m, (int)(angle * 2048.0f / 6.2831855f));
                            vec3_mul_matrix(&aim.v, &m.m, &to_target.v);
                        } else {
                            copy_vec3(&aim.v, &to_target.v);
                        }
                    }
                    add_to_vec3(&aim.v, SUBJECT_POS(self));
                } else {
                    copy_vec3(&aim.v, &target.v);
                }
                camera_apply(camera, &aim.v, 0, camera_lag_distance != 0.0f);
            } else if (w->look_mode == 3) {
                PaddedVec offset;
                PaddedVec across;
                float along, length;

                copy_vec3(&target.v, SUBJECT_POS(self));
                sub_vec3(&offset.v, &look.v, &target.v);
                cross_vec3(&across.v, &camera_spline_e_point, &offset.v);
                across.v.y = 0.0f;
                along = dot_vec3(&offset.v, &across.v);
                length = vec3_length_inline(&across.v);
                across.v.x *= cos_table[(int)(w->spline_angle * 2048.0f / 360.0f) & TURN_MASK];
                across.v.z *= cos_table[(int)(w->spline_angle * 2048.0f / 360.0f) & TURN_MASK];
                across.v.y = sin_table[(int)(w->spline_angle * 2048.0f / 360.0f) & TURN_MASK] * length;
                if (0.0f < along) {
                    side = 1;
                    add_vec3(&target.v, &target.v, &across.v);
                } else {
                    side = -1;
                    sub_vec3(&target.v, &target.v, &across.v);
                }
                if (side != camera_spline_side) {
                    camera_focus_reset_done = 1;
                    camera_focus_reset(0);
                }
                camera_spline_side = side;
                camera_apply(camera, &target.v, 0, camera_lag_distance != 0.0f);
            } else {
                camera_apply(camera, &look.v, 0, camera_lag_distance != 0.0f);
            }
            break;
        }
        case 'G':
            camera_look_point(self, subject, 17, &look.v);
            {
                path_spline_walk(&point.v, w->spline, &w->walk_segment, &w->walk_time);
                set_position(self, &point.v);
            }
            if (w->look_mode == 2)
                camera_apply(camera, 0, SUBJECT_ROWS(self), 0);
            else
                camera_apply(camera, &look.v, 0, 0);
            break;
        case 'H':
            camera_look_point(self, subject, 17, &look.v);
            if (path_spline_walk(&point.v, w->spline, &w->walk_segment, &w->blend_time)) {
                set_position(self, &point.v);
                if (w->look_mode == 2)
                    camera_apply(camera, 0, SUBJECT_ROWS(self), 0);
                else
                    camera_apply(camera, &look.v, 0, 0);
            } else {
                trigger_set(w->flag_out, 1);
                w->flag_a = 255;
                w->flag_b = 255;
                cinematic_mode_set(2);
            }
            break;
        case 'I': {
            Actor *target;
            float saved_view;
            int blocked, saved_section;
            float lift = 3.25f;    /* the eye above what it looks at */

            camera_lockon_stamp = update_counter;
            if (w->class_id == 'I')
                target = actor_by_decl_index(w->lock_decl);
            else
                target = ((Player *)subject)->target;
            if (LOCKON_DIRECTION->x == 0.0f && LOCKON_DIRECTION->y == 0.0f && LOCKON_DIRECTION->z == 0.0f) {
                {
                    PaddedVec ahead;

                    camera_forward_vector(&ahead.v, &game_camera);
                    set_vec3(LOCKON_DIRECTION, ahead.v.x, 0.0f, ahead.v.z);
                }
                vec3_normalize_inline(LOCKON_DIRECTION);
            }
            {
                PaddedVec eye;         /* where the camera goes */
                PaddedVec at;          /* what it looks at */
                PaddedVec turned;      /* the target in a frame's axes */
                PaddedVec saved_pos;
                PaddedVec from;        /* where the tests of the eye start */

                copy_vec3(&eye.v, SUBJECT_POS(subject));
                blocked = 1;
                copy_vec3(&saved_pos.v, SUBJECT_POS(self));
                saved_view = w->view_window;
                saved_section = w->forced_section;
                if (w->class_id == 'I')
                    w->blend_used = 0.119999997f;
                else
                    w->blend_used = 0.649999976f;
                if (target) {
                    PaddedVec offset;
                    AlignedMatrix m;
                    float distance, eye_distance;

                    set_vec3(&offset.v, SUBJECT_POS(target)->x - eye.v.x, 0.0f, SUBJECT_POS(target)->z - eye.v.z);
                    matrix_identity(&m.m);
                    {
                        PaddedVec facing;
                        PaddedVec up;

                        copy_vec3(&facing.v, LOCKON_DIRECTION);
                        set_vec3(&up.v, 0.0f, 1.0f, 0.0f);
                        actor_face_direction(&m.m, &facing.v, &up.v);
                    }
                    matrix_invert_rotation(&m.m);
                    vec3_mul_matrix(&turned.v, &m.m, &offset.v);
                    turned.v.y = 0.0f;
                    {
                        PaddedVec side;

                        set_vec3(&side.v, LOCKON_DIRECTION->z, 0.0f, -LOCKON_DIRECTION->x);
                        {
                            PaddedVec step;

                            scale_vec3(&step.v, &side.v, turned.v.x * 0.5f);
                            add_vec3(&eye.v, &eye.v, &step.v);
                        }
                        copy_vec3(&at.v, &eye.v);
                        at.v.y += 1.61500001f;
                        {
                            float far = __builtin_fabsf(turned.v.x) * 0.5f + 2.75f - (turned.v.z - 1.0f);

                            distance = 2.75f < far ? far : 2.75f;
                        }
                        copy_vec3(&from.v, &at.v);
                        from.v.y += 0.5f;
                        {
                            PaddedVec step;
                            PaddedVec back;

                            neg_vec3(&back.v, LOCKON_DIRECTION);
                            scale_vec3(&step.v, &back.v, distance);
                            add_vec3(&eye.v, &eye.v, &step.v);
                        }
                        eye.v.y += lift;
                        camera_follow_probe(&from.v, &eye.v, &eye.v, (RwV3d *)1);   /* its last argument is a flag */
                        actor_segment_query(0, &from.v, &eye.v, &eye.v, 108, 2.75f);
                        set_position(self, &eye.v);
                        eye_distance = point_distance(&eye.v, &at.v);
                        {
                            AlignedMatrix view;
                            PaddedVec along;
                            PaddedVec up;
                            PaddedVec there;
                            PaddedVec seen;

                            matrix_identity(&view.m);
                            sub_vec3(&along.v, &at.v, &eye.v);
                            set_vec3(&up.v, 0.0f, 1.0f, 0.0f);
                            actor_matrix_look_along(&view.m, &along.v, &up.v);
                            matrix_invert_rotation(&view.m);
                            vec3_mul_matrix(&turned.v, &view.m, &offset.v);
                            turned.v.y = 0.0f;
                            copy_vec3(&there.v, SUBJECT_POS(subject));
                            there.v.y += 1.70000005f;
                            copy_vec3(&seen.v, &eye.v);
                            collision_line_test(&there.v, &seen.v, &seen.v, 0);
                            if (same_vec3(&seen.v, &eye.v)) {
                                if (__builtin_fabsf(turned.v.x) * 0.5f <= eye_distance
                                    && __builtin_fabsf(turned.v.x) <= 6.0f) {
                                    if (__builtin_fabsf(turned.v.z) <= 7.0f) {
                                        blocked = 0;
                                    } else {
                                        PaddedVec forward;

                                        actor_forward(&forward.v, subject);
                                        if (0.0f < dot_vec3(LOCKON_DIRECTION, &forward.v))
                                            blocked = 0;
                                    }
                                }
                            }
                            {
                                PaddedVec aim_point;
                                PaddedVec end;

                                copy_vec3(&end.v, &eye.v);
                                actor_send_message(target, self, MSG_AIM_POINT, (int)&aim_point.v, 0);
                                if (collision_line_test(&aim_point.v, &end.v, &end.v, 0))
                                    blocked = 1;
                            }
                        }
                    }
                }
                if (camera_lockon_blocked == 0 && blocked)
                    camera_lockon_blocked = 1;
                if (camera_lockon_blocked >= 1 && camera_lockon_blocked <= 9) {
                    camera_lockon_blocked++;
                    blocked = 1;
                }
                if (camera_lockon_blocked >= 10)
                    camera_lockon_blocked = 0;
                if (blocked) {
                    copy_vec3(&eye.v, SUBJECT_POS(subject));
                    copy_vec3(&at.v, &eye.v);
                    at.v.y += 1.61500001f;
                    {
                        PaddedVec step;
                        PaddedVec back;

                        neg_vec3(&back.v, LOCKON_DIRECTION);
                        scale_vec3(&step.v, &back.v, 2.75f);
                        add_vec3(&eye.v, &eye.v, &step.v);
                    }
                    eye.v.y += lift;
                    copy_vec3(&from.v, &at.v);
                    from.v.y += 0.5f;
                    camera_follow_probe(&from.v, &eye.v, &eye.v, (RwV3d *)1);   /* its last argument is a flag */
                    actor_segment_query(0, &from.v, &eye.v, &eye.v, 108, 2.75f);
                    if (camera_lockon_held == 0)
                        w->blend_time = 0.0f;
                    camera_lockon_held = 1;
                    {
                        PaddedVec aim;

                        if (target) {
                            {
                                PaddedVec way;

                                sub_vec3(&way.v, SUBJECT_POS(target), SUBJECT_POS(subject));
                                copy_vec3(&aim.v, &way.v);
                            }
                            vec3_normalize_inline(&aim.v);
                        } else {
                            PaddedVec forward;

                            actor_forward(&forward.v, subject);
                            copy_vec3(&aim.v, &forward.v);
                        }
                        if (!camera_lockon_frozen)
                            vec2_rotate_toward(LOCKON_DIRECTION, &aim.v, 0.150000006f);
                    }
                } else {
                    if (camera_lockon_held == 1)
                        w->blend_time = 0.0f;
                    camera_lockon_held = 0;
                }
                at.v.y += 0.5f;
                w->view_window = 90.0f;
                set_position(self, &eye.v);
                if (camera_last_class != 'I' || target != camera_lockon_target)
                    w->blend_time = 0.0f;
                if (camera_lockon_update < update_counter - 1)
                    camera_lockon_countdown = 0;
                camera_lockon_update = update_counter;
                camera_cut_pending = 0;
                {
                    PaddedVec here;
                    PaddedVec there;

                    if (camera_lockon_countdown != 0
                        || (copy_vec3(&here.v, SUBJECT_POS(self)), copy_vec3(&there.v, &at.v),
                            vec3_distance_inline(&here.v, &there.v)) < 0.25f) {
                        PaddedVec place;

                        camera_cut_pending = 1;
                        if (camera_lockon_countdown <= 0) {
                            camera_lockon_countdown = 8;
                            w->blend_time = 0.0f;
                        } else {
                            camera_lockon_countdown--;
                        }
                        copy_vec3(&place.v, SUBJECT_POS(subject));
                        place.v.y = eye.v.y;
                        set_position(self, &place.v);
                        if (target) {
                            copy_vec3(&at.v, SUBJECT_POS(target));
                        } else {
                            PaddedVec forward;

                            actor_forward(&forward.v, subject);
                            add_vec3(&at.v, &at.v, &forward.v);
                        }
                        w->blend_used = 0.349999994f;
                    }
                }
                if (world_sections[w->forced_section].name[0] == 0)
                    w->forced_section = world_section_at_fn(&at.v, -1);
                if (scope_camera_restored) {
                    scope_camera_restored = 0;
                    w->blend_time = w->blend_used = w->blend;
                }
                camera_apply(camera, &at.v, 0, 0);
                set_position(self, &saved_pos.v);
                camera_lockon_target = target;
                w->view_window = saved_view;
                w->forced_section = saved_section;
            }
            break;
        }
        case 'J': {
            PaddedVec offset;
            float scale = __builtin_fabsf(w->distance);

            {
                PaddedVec forward;

                actor_forward(&forward.v, subject);
                scale_vec3(&offset.v, &forward.v, scale);
            }
            if (actor_joint_world_position(subject, w->joint, &look.v)) {
                add_vec3(&look.v, &look.v, &offset.v);
            } else {
                look.v.x = offset.v.x;
                look.v.z = offset.v.z;
                look.v.y = 1.7f;
                add_to_vec3(&look.v, SUBJECT_POS(subject));
            }
            look.v.y += w->joint_offset_y;
            look.v.x += w->joint_offset_x;
            set_position(self, &look.v);
            if (0.0f < w->distance)
                sub_vec3(&look.v, &look.v, &offset.v);
            else
                add_vec3(&look.v, &look.v, &offset.v);
            camera_apply(camera, &look.v, 0, 0);
            break;
        }
        default:
            break;
        }
        camera_last_class = cls;
        camera_last_tracked = camera;
        if (!w->fog_zone)
            return;
        {
            PaddedVec eye;
            PaddedVec forward;
            PaddedVec ahead;
            PaddedVec start;
            float distance, near_fog, far_fog;
            unsigned int colour;

            camera_eye_position(&eye.v, &game_camera);
            camera_forward_vector(&forward.v, &game_camera);
            ahead.v.x = eye.v.x + forward.v.x * 10.0f;
            ahead.v.z = eye.v.z + forward.v.z * 10.0f;
            set_vec3(&start.v, w->start_pos.x, w->start_pos.y, w->start_pos.z);
            ahead.v.y = start.v.y;
            distance = point_distance(&ahead.v, &start.v);
            if (distance < w->fog_zone_near) {
                far_fog = w->fog_far;
                near_fog = w->fog_near;
                colour = w->fog_colour;
            } else if (w->fog_zone_far < distance) {
                far_fog = w->fog_end_far;
                near_fog = w->fog_end_near;
                colour = w->fog_end_colour;
            } else {
                float t = (distance - w->fog_zone_near) / (w->fog_zone_far - w->fog_zone_near);
                unsigned int a, b;
                unsigned int red, green, blue;

                far_fog = (1.0f - t) * w->fog_far + t * w->fog_end_far;
                near_fog = (1.0f - t) * w->fog_near + t * w->fog_end_near;
                a = w->fog_colour;
                b = w->fog_end_colour;
                red = (int)((float)(a & 0xff) * (1.0f - t) + (float)(b & 0xff) * t);
                green = (int)((float)((a & 0xff00) >> 8) * (1.0f - t) + (float)((b & 0xff00) >> 8) * t);
                blue = (int)((float)((a & 0xff0000) >> 16) * (1.0f - t) + (float)((b & 0xff0000) >> 16) * t);
                colour = (red & 0xff) + ((green & 0xff) << 8) + ((blue & 0xff) << 16);
            }
            fog_set_range(near_fog, far_fog);
            fog_set_colour(colour);
        }
    } else {
        /* a scope or guided view is up: release every scene camera */
        camera_queued_current = scene_camera_current;
        camera_queued_release = scene_camera_release;
        scene_camera_current = 0;
        scene_camera_release = 0;
        if (!camera_swap_pending && (scope_view_active || player_scope_pending_end)) {
            camera_swap_target = camera;
            camera_swap_pending = 1;
        }
        if ((unsigned int)(w->class_id - 67) >= 2 && w->state == 1)
            w->state = 0;
    }
}
