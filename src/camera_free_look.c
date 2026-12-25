/* camera_free_look 0x110b60: byte for byte the original's (match_check.py: MATCH, 2026-11-19). The follow
 * camera's free look. While the shoulder pair is held (both L2 and R2; the one button in analog mode) the eye sits
 * 2.0 above the subject (its centre when attached), looking along the subject's forward turned by the right stick
 * (yaw -1.5 x x, pitch 0.5 x factor x y); the eye is pulled in by a line test and an actor query (radius 1.5,
 * options 0x6c), the blend set to 0.12 and the camera placed. Not held: the saved amount is cleared, the used blend
 * follows word 21 and the free look's state is cleared. The negated forward (neg_fwd) is stored and never read, as
 * in the original (verified: its three stores).
 *
 * What the original's shape needed (each verified by match_check):
 * - the factor clamped as MAX(MIN(f, 1), 0) written out, the inner MIN twice (its second copy as !(1 < f) ? f : 1);
 * - the pad read through PadPortWide (input.h): the buttons as a 32-bit word in analog mode and a 64-bit one
 *   otherwise, the right stick as floats of the same record (the original's one high part of 0x34fdc0 kept);
 * - the forward copied in each arm of an if (the original's per-arm first load), by small vector helpers;
 * - the unit vector of the aim worked on in place through a pointer to `up` (lqc2/sqc2 on it, no temporary);
 * - the look point (3 ahead) computed before the eye point (1 behind). */
#include "camera_actor.h"
#include "collision.h"
#include "input.h"
#include "maths.h"

static __inline__ void v3_set(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void v3_neg(RwV3d *d, RwV3d *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

/* The unit vector of *v, in place on VU0; v must be 16-byte aligned (lqc2/sqc2 on it; verified). */
static __inline__ void free_look_normalize(RwV3d *v)
{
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
        : : "r"(v) : "memory");
}

void camera_free_look(CameraActor *camera, Actor *subject)
{
    CameraWords *words = &camera->words;
    RwV3d p, fwd, neg_fwd, aim, up;
    RwMatrix m;
    RwV3d look, back, neg;
    RwV3d *src;
    float factor, f;

    f = words->free_look_factor;
    factor = (1.0f < f ? 1.0f : f) < 0.0f ? 0.0f : (!(1.0f < f) ? f : 1.0f);
    if (!(pad_analog_mode ? (PAD_PORT0_WIDE->buttons.word & 4) != 0
                          : (PAD_PORT0_WIDE->buttons.wide & 3) == 3)) {
        words->blend_time = 0.0f;
        if (words->blend != words->blend_time)
            words->blend_used = words->blend;
        camera_free_look_state = 0;
        return;
    }
    src = subject->attach ? actor_target_position(subject->attach) : &subject->pos;
    p.x = src->x;
    p.y = src->y;
    p.z = src->z;
    p.y = p.y + 2.0f;
    if (subject->attach)
        v3_copy(&fwd, (RwV3d *)((char *)path_point_position(subject->attach) + 32));
    else
        v3_copy(&fwd, &subject->forward);
    v3_neg(&neg_fwd, &fwd);
    v3_set(&aim, -PAD_PORT0_WIDE->right_stick[0] * 1.5f, factor * 0.5f * PAD_PORT0_WIDE->right_stick[1], 1.0f);
    {
        RwV3d *u = &up;

        v3_copy(u, &aim);
        free_look_normalize(u);
        v3_copy(&aim, u);
    }
    matrix_identity(&m);
    v3_set(&up, 0.0f, 1.0f, 0.0f);
    actor_matrix_look_along(&m, &fwd, &up);
    vec3_mul_matrix(&look, &m, &aim);   /* the aim turned into the world: the view direction */
    neg.x = -look.x;
    neg.y = -look.y;
    neg.z = -look.z;
    look.x = look.x * 3.0f + p.x;       /* the look point, 3 ahead */
    look.y = look.y * 3.0f + p.y;
    look.z = look.z * 3.0f + p.z;
    back.x = neg.x + p.x;               /* the eye, 1 behind */
    back.y = neg.y + p.y;
    back.z = neg.z + p.z;
    collision_line_test(&p, &back, &back, 0);
    actor_segment_query(0, &p, &back, &back, 108, 1.5f);
    words->blend_time = 0.0f;
    words->blend_used = 0.12f;
    v3_copy(&camera->actor.pos, &back);
    camera->actor.flags |= ACTOR_MOVED;
    camera_apply(camera, &look, 0, 0);
}
