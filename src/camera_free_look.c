/* camera_free_look 0x110b60: the follow camera's free look. While the
 * shoulder pair is held (both L2 and R2; the one button in analog mode) the
 * eye sits 2.0 above the subject (its centre when attached), looking along
 * the subject's forward turned by the right stick (yaw -1.5 x x, pitch
 * 0.5 x factor x y); the eye is pulled in by a line test and an actor
 * query (radius 1.5, options 0x6c), the blend set to 0.12 and the camera
 * placed. Not held: the saved amount is cleared, the used blend follows
 * word 21 and the free look's state is cleared. */
#include "camera_actor.h"
#include "collision.h"

void camera_free_look(CameraActor *camera, Actor *subject)
{
    CameraWords *words = &camera->words;
    RwMatrix m;
    RwV3d p, fwd, neg_fwd, aim, up, x, back, look;
    RwV3d *src;
    float factor, pitch;
    int held;

    factor = words->free_look_factor;
    if (1.0f < factor)
        factor = 1.0f;
    else if (factor < 0.0f)
        factor = 0.0f;
    if (pad_analog_mode)
        held = (pad_buttons & 4) != 0;
    else
        held = (pad_buttons & 3) == 3;
    if (!held) {
        words->word42 = 0.0f;
        if (words->blend != words->word42)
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
        src = (RwV3d *)((char *)path_point_position(subject->attach) + 32);
    else
        src = &subject->forward;
    fwd.x = src->x;
    fwd.y = src->y;
    fwd.z = src->z;
    pitch = factor * 0.5f;
    pitch = pitch * pad_right_stick[1];
    neg_fwd.x = -fwd.x;
    neg_fwd.y = -fwd.y;
    neg_fwd.z = -fwd.z;
    aim.x = (-pad_right_stick[0]) * 1.5f;
    aim.y = pitch;
    aim.z = 1.0f;
    up = aim;
    camera_vu0_normalize(&up);
    aim = up;
    matrix_identity(&m);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    actor_matrix_look_along(&m, &fwd, &up);
    vec3_mul_matrix(&x, &m, &aim);
    back.x = (-x.x) + p.x;
    back.y = (-x.y) + p.y;
    back.z = (-x.z) + p.z;
    look.x = x.x * 3.0f + p.x;
    look.y = x.y * 3.0f + p.y;
    look.z = x.z * 3.0f + p.z;
    collision_line_test(&p, &back, &back, 0);
    actor_segment_query(1.5f, 0, &p, &back, &back, 108);
    words->word42 = 0.0f;
    words->blend_used = 0.12f;
    camera->actor.pos.x = back.x;
    camera->actor.pos.y = back.y;
    camera->actor.pos.z = back.z;
    camera->actor.flags |= ACTOR_MOVED;
    camera_apply(camera, &look, 0, 0);
}
