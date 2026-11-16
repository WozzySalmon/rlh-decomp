/* actor_body_shape 0x18cd10: fits the actor's collision body to its box: body +0x30/+0x34/+0x38 take the box size,
 * +0x40.. the box centre, then size and centre are trimmed per actor kind and model group (a smaller footprint for
 * most actors, a lower centre for kinds 9/0x36/0x18, ...) and the body's reach (+0x50) is set from the footprint.
 * The numbers are the original's (verified from the disassembly); what each trim means is open. */
#include "body.h"
#include "actor_kind.h"

/* The length of v taken on VU0 as the original does here: lqc2, vmul, vaddy/vaddz, vsqrt (verified). */
static float vu0_length(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    float r;

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %1\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r), "+m"(t) : : "$8");
    return r;
}

void actor_body_shape(Actor *actor)
{
    Body *body = (Body *)actor->body;
    AnimState *anim = actor->anim;
    int clamped = 0;
    int kind;

    body->box_half_x = actor->box_size_x;
    body->step = actor->height;
    body->box_half_z = actor->box_size_z;
    if (anim) {
        int group = anim->group;

        if (group >= 7 && group < 96 && group != 54 && group != 55 && group != 56 &&
            group != 94 && group != 90) {
            if (body->box_half_x > 1.75f)
                body->box_half_x = 1.75f;
            if (body->box_half_z > 1.75f)
                body->box_half_z = 1.75f;
            clamped = 1;
        }
    }
    body->centre.x = actor->box_centre_x;
    body->centre.y = actor->field_124;
    body->centre.z = actor->box_centre_z;
    kind = actor->kind;
    if (kind == KIND_DOOR || kind == KIND_IRIS_DOOR || kind == KIND_WATER) {
        body->centre.y = body->centre.y - (body->step * 0.5f - 0.1f);
    } else if (anim && anim->group == 16) {
        float y = body->centre.y;

        body->step = 0.5f;
        body->centre.y = y - 0.25f;
    } else {
        float h = body->step;

        body->centre.y = 0.1f;
        body->step = h - 0.1f;
    }
    if (kind == KIND_PLATFORM) {
        body->box_half_x *= 0.5f;
        body->box_half_z *= 0.5f;
        actor->height = 2.0f;
        body->step = 2.0f;
    } else {
        float f;

        if (kind == KIND_PLAYER) {
            f = 0.5f;
        } else if (anim && (unsigned int)(anim->group - 141) < 2) {
            actor->box_size_z = actor->box_size_z - 0.6f;
            goto after_trim;
        } else if (kind == KIND_DOOR || kind == KIND_IRIS_DOOR || kind == KIND_WATER || kind == KIND_INVISIBLE_DOOR) {
            f = 0.5f;
        } else {
            f = 0.375f;
        }
        body->box_half_x *= f;
        body->box_half_z *= f;
    }
after_trim:
    if (actor->type == 0x66) {
        body->radius = vu0_sqrt(actor->box_size_x * actor->box_size_x + actor->height * actor->height +
                                actor->box_size_z * actor->box_size_z) * 0.35f;
    } else {
        RwV3d half;

        half.x = body->box_half_x;
        half.y = 0.0f;
        half.z = body->box_half_z;
        body->radius = vu0_length(&half);
        if (clamped && body->radius > 0.8f)
            body->radius = 0.8f;
    }
    if (kind == KIND_PLAYER || kind == KIND_NPC) {
        body->step = body->step - 0.27f;
        body->centre.y = body->centre.y + 0.27f;
    } else if (kind == KIND_CREATURE) {
        int model = actor->model;

        body->centre.y = body->centre.y + 0.2f;
        if (model != 64 && model != 67 && model != 17)
            body->step = body->step - 0.2f;
        if ((unsigned int)(model - 71) < 4)
            body->centre.y = body->centre.y + 0.1f;
    }
}
