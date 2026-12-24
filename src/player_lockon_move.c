/* player_lockon_move 0x13b368: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, the camera heading is made unit in its own buffer and the matrix is
 * inverted in place, and it is built as C++).
 * The player's movement while locked on a target: faces the target, turns the lock view's direction, starts a dodge
 * roll from the stick, or steps 0.1 along the camera-relative right stick and picks the strafe state. */
#define BUILT_AS_CXX
#include "player.h"
#include "input.h"
#include "camera_actor.h"
#include "camera_track.h"
#include "attach.h"
#include "chase.h"
#include "system.h"
#include "screen.h"
#include "maths.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f774, int player_aim_flag_774);
OWN(0x40f778, int pad_analog_mode);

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

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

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

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = v->x * k;
    dst->y = v->y * k;
    dst->z = v->z * k;
}

/* The player's data block at actor +0x168, only the word this function reads. */
typedef struct LockonData {
    char unknown_00[0xa0];
    int armed;                   /* +0xa0 (+0x208) */
} LockonData;

/* o = the unit vector of (x, y, z), worked out in the scratch vector v (volatile, as maths.h's helpers' is). */
static __inline__ void set_unit(RwV3d *o, RwV3d *v, float x, float y, float z)
{
    volatile float *p = (volatile float *)v;

    p[0] = x;
    p[1] = y;
    p[2] = z;
    VU0_NORMALIZE_AT(p);
    o->x = p[0];
    o->y = p[1];
    o->z = p[2];
}

/* o = the camera's heading, flat and one long. */
static __inline__ void flat_camera_heading(RwV3d *o)
{
    PaddedVec v;

    camera_forward_vector(&v.v, &game_camera);
    set_unit(o, &v.v, v.v.x, 0.0f, v.v.z);
}

/* Turns the matrix's rows into its inverse's (a rotation's inverse is its transpose), about no position. */
static __inline__ void invert_turn(RwMatrix *m)
{
    PaddedVec r;
    PaddedVec u;
    PaddedVec a;
    PaddedVec pos;
    PaddedVec sum;
    PaddedVec part;
    PaddedVec px;
    PaddedVec py;
    PaddedVec pz;

    set_vec3(&r.v, m->right.x, m->up.x, m->at.x);
    set_vec3(&u.v, m->right.y, m->up.y, m->at.y);
    set_vec3(&a.v, m->right.z, m->up.z, m->at.z);
    scale_vec3(&px.v, &r.v, 0.0f);
    scale_vec3(&py.v, &u.v, 0.0f);
    add_vec3(&part.v, &px.v, &py.v);
    scale_vec3(&pz.v, &a.v, 0.0f);
    add_vec3(&sum.v, &part.v, &pz.v);
    neg_vec3(&pos.v, &sum.v);
    copy_vec3(&m->right, &r.v);
    copy_vec3(&m->up, &u.v);
    copy_vec3(&m->at, &a.v);
    copy_vec3(&m->pos, &pos.v);
    *(float *)&m->flags = 0.0f;
    *(float *)&m->pad1 = 0.0f;
    *(float *)&m->pad2 = 0.0f;
    *(float *)&m->pad3 = 1.0f;
}

int player_lockon_move(Player *p, int flags)
{
    LockonData *data = (LockonData *)ACTOR_DATA(&p->actor);
    int dodge;

    player_aim_flag_730 = 1;
    if (lockon_move_vector[0] == 0.0f && lockon_move_vector[1] == 0.0f && lockon_move_vector[2] == 0.0f)
        flat_camera_heading((RwV3d *)lockon_move_vector);
    camera_lockon_frozen = 0;
    if (pad_analog_mode) {
        if (PAD_PORT0_WIDE->left_stick[0] != 0.0f) {
            vec_rotate_y_table((RwV3d *)lockon_move_vector, (-PAD_PORT0_WIDE->left_stick[0]) * 5.0f * 0.017453292f);
            camera_lockon_frozen = 1;
        }
    } else if (PAD_PORT0_WIDE->buttons.word & 1) {
        vec_rotate_y_table((RwV3d *)lockon_move_vector, -0.06544985f);
        camera_lockon_frozen = 1;
    } else if (PAD_PORT0_WIDE->buttons.word & 2) {
        vec_rotate_y_table((RwV3d *)lockon_move_vector, 0.06544985f);
        camera_lockon_frozen = 1;
    }
    {
        PaddedVec d;

        {
            RwV3d *there = p->target->attach ? actor_target_position(p->target->attach) : &p->target->pos;
            RwV3d *here = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            float x = there->x - here->x;
            float z = there->z - here->z;

            set_vec3(&d.v, x, 0.0f, z);
        }
        vec3_normalize_inline(&d.v);
        {
            PaddedVec dir;
            PaddedVec up;

            copy_vec3(&dir.v, &d.v);
            set_vec3(&up.v, 0.0f, 1.0f, 0.0f);
            actor_face_direction((RwMatrix *)&p->actor.right, &dir.v, &up.v);
        }
        dodge = player_dodge_timer;
        if (dodge == 0) {
            float x = (float)-PAD_PORT0_WIDE->stick_whole[0];
            float y = (float)PAD_PORT0_WIDE->stick_whole[1];
            float ny = 0.0f;
            float nx = 0.0f;
            float length = vu0_sqrt(x * x + y * y);

            if ((double)length > 1e-6) {
                nx = x / length;
                ny = y / length;
            }
            if (nx != 0.0f || ny != 0.0f) {
                if ((flags & 0x40000) || player_aim_flag_774) {
                    float deg;
                    float size;

                    flat_camera_heading((RwV3d *)dodge_vector);
                    size = sqrtf(nx * nx + ny * ny);
                    deg = atan2f(nx / size, ny / size) * 57.295776f;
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
                }
                player_aim_flag_774 = 0;
            } else {
                if (PAD_PORT0_WIDE->buttons.word & 4)
                    player_aim_flag_774 = 1;
                else
                    player_aim_flag_774 = 0;
            }
        }
        if (dodge <= 0 && (PAD_PORT0_WIDE->right_stick[0] != 0.0f || PAD_PORT0_WIDE->right_stick[1] != 0.0f)) {
            PaddedVec heading;
            float side;
            float ang = atan2f(-PAD_PORT0_WIDE->right_stick[0], -PAD_PORT0_WIDE->right_stick[1]);

            camera_forward_vector(&heading.v, &game_camera);
            heading.v.y = 0.0f;
            vec3_normalize_inline(&heading.v);
            vec_rotate_y_table(&heading.v, ang);
            copy_vec3(&p->actor.last_pos, p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos);
            p->actor.flags2 |= 0x40000;
            {
                PaddedVec place;

                {
                    RwV3d *here = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
                    PaddedVec step;

                    scale_vec3(&step.v, &heading.v, 0.10000001f);
                    add_vec3(&place.v, here, &step.v);
                }
                actor_set_body_position(&p->actor, &place.v);
            }
            {
                PaddedVec local;
                PaddedVec gap;      /* unused: the original's frame leaves these 16 bytes */
                RwMatrix m;

                matrix_copy(&m, &p->actor.right);
                invert_turn(&m);
                vec3_mul_matrix(&local.v, &m, &heading.v);
                side = -atan2f(local.v.x, local.v.z);
            }
            if (-0.43633232f <= side && side < 0.43633232f)
                p->state = PLAYER_WALK;
            else if (-2.7052603f <= side && side < -0.43633232f)
                p->state = PLAYER_SIDE_STEP_LEFT;
            else if (0.43633232f <= side && side < 2.7052603f)
                p->state = PLAYER_SIDE_STEP_RIGHT;
            else
                p->state = PLAYER_WALK_BACK;
        } else if (p->state != PLAYER_ONESHOT_CLIP && p->state != PLAYER_DODGE) {
            p->state = data->armed ? PLAYER_WEAPON_POSE : PLAYER_IDLE;
        }
        p->actor.speed = 1e-6f;
        return 1;
    }
}
