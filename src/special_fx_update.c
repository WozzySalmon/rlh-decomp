/* special_fx_update 0x1d4348: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors and
 * matrices sit in blocks of their own, the colour is packed red, green, blue, alpha, and rows are copied whole, and
 * it is built as C++).
 * Per-update of a special-fx actor: with the actor visible and a colour entry, sets the tint fields (+0x2a4 to
 * +0x2b4); mode 0 turns it to the camera's axes, mode 1 puts it at the source actor; fades the colour between the
 * entry's two RGBA values over the duration; spins it by the spin entry (degrees per second over 30) and grows its
 * scale; deletes it once its age passes the duration, and adds 1/30 to the age (verified from the words; roles
 * inferred). */
#define BUILT_AS_CXX
#include "special_fx.h"
#include "camera.h"
#include "joint_pose.h"
#include "player.h"
#include "renderware.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* The two effects' settings, as their payload's words hold them (verified use; roles inferred). */
typedef struct TintFade {
    float amount;                /* +0x00 the tint's amount, moved by step every update */
    float step;                  /* +0x04 */
    unsigned char from[4];       /* +0x08 the colour at the start */
    unsigned char to[4];         /* +0x0c the colour at the end; all 0 for no fade */
} TintFade;
typedef struct SpinGrow {
    float x;                     /* +0x00 degrees a second about each axis */
    float y;
    float z;
    float grow;                  /* +0x0c added to the scale, a second */
} SpinGrow;

/* Where an actor is: the point it is attached at, else its own position. */
#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *v)
{
    float x = -v->x;
    float y = -v->y;
    float z = -v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* RenderWare's own way to set a matrix to the identity (a macro there too). */
#define SET_IDENTITY(m) \
    do { \
        (m)->right.x = (m)->up.y = (m)->at.z = 1.0f; \
        (m)->right.y = (m)->right.z = (m)->up.x = 0.0f; \
        (m)->up.z = (m)->at.x = (m)->at.y = 0.0f; \
        (m)->pos.x = (m)->pos.y = (m)->pos.z = 0.0f; \
        (m)->flags |= 0x20003; \
    } while (0)

/* A byte of the colour between two, t of the way. */
#define BETWEEN(n) ((int)(back * (float)fade->from[n] + t * (float)fade->to[n]))

void special_fx_update(Actor *actor)
{
    SpecialFxData *d = SPECIAL_FX(actor);
    TintFade *fade = 0;
    SpinGrow *spin = 0;

    if (d->slot[6])
        fade = (TintFade *)&d->slot[6]->payload;
    if (d->slot[7])
        spin = (SpinGrow *)&d->slot[7]->payload;
    if ((actor->flags & 2) && fade) {
        ACTOR_TINT_RISING(actor) = 1;
        ACTOR_TINT_RATE(actor) = 1.0f;
        ACTOR_FIELD(actor, int, 0x2a8) = *(int *)fade->from;
        ACTOR_FIELD(actor, float, 0x2ac) = fade->amount;
    }
    switch (d->mode) {
    case 0: {
        PaddedVec forward;
        PaddedVec up;
        PaddedVec right;
        PaddedVec back;

        camera_forward_vector(&forward.v, &game_camera);
        camera_up_vector(&up.v, &game_camera);
        camera_right_vector(&right.v, &game_camera);
        neg_vec3(&back.v, &right.v);
        copy_vec3(&actor->right, &back.v);
        copy_vec3(&actor->up, &up.v);
        neg_vec3(&back.v, &forward.v);
        copy_vec3(&actor->forward, &back.v);
        break;
    }
    case 1:
        copy_vec3(&actor->pos, POSITION(d->source));
        break;
    }
    if (fade) {
        ACTOR_FIELD(actor, float, 0x2ac) = fade->amount;
        fade->amount += fade->step;
        if (*(int *)fade->to) {
            float t = d->age <= d->duration ? d->age / d->duration : 1.0f;
            float back = 1.0f - t;

            int r = BETWEEN(0);
            int g = BETWEEN(1);
            int b = BETWEEN(2);
            int a = BETWEEN(3);

            ACTOR_FIELD(actor, int, 0x2a8) = (r & 0xff) + ((g & 0xff) << 8) + ((b & 0xff) << 16) + (a << 24);
        }
    }
    if (spin) {
        if (spin->x != 0.0f || spin->y != 0.0f || spin->z != 0.0f) {
            RwMatrix from;
            RwMatrix turn;
            RwMatrix to;
            PaddedVec axis;
            RwV3d pos;

            frame_copy_matrix(&from, &actor->right);
            pos = from.pos;
            {
                RwV3d *p = &from.pos;

                p->x = 0.0f;
                p->y = 0.0f;
                p->z = 0.0f;
            }
            RwMatrixUpdate(&from);
            SET_IDENTITY(&turn);
            if (spin->x != 0.0f) {
                axis.v.x = 1.0f;
                axis.v.y = 0.0f;
                axis.v.z = 0.0f;
                RwMatrixRotate(&turn, &axis.v, spin->x * (1.0f / 30.0f), 2);
            }
            if (spin->y != 0.0f) {
                axis.v.x = 0.0f;
                axis.v.y = 1.0f;
                axis.v.z = 0.0f;
                RwMatrixRotate(&turn, &axis.v, spin->y * (1.0f / 30.0f), 2);
            }
            if (spin->z != 0.0f) {
                axis.v.x = 0.0f;
                axis.v.y = 0.0f;
                axis.v.z = 1.0f;
                RwMatrixRotate(&turn, &axis.v, spin->z * (1.0f / 30.0f), 2);
            }
            RwMatrixMultiply(&to, &from, &turn);
            to.pos = pos;
            RwMatrixUpdate(&to);
            copy_vec3(&actor->right, &to.right);
            copy_vec3(&actor->up, &to.up);
            copy_vec3(&actor->forward, &to.at);
            copy_vec3(&actor->pos, &to.pos);
        }
        if (spin->grow != 0.0f)
            actor->model_scale += spin->grow * (1.0f / 30.0f);
    }
    if (d->age > d->duration)
        actor_delete(actor);
    d->age += 1.0f / 30.0f;
}
