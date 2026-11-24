/* actor_body_shape 0x18cd10: byte for byte the original's (match_check.py: MATCH, 2026-11-24).
 * Fits the actor's collision body to its box: body +0x30/+0x34/+0x38 take the box size, +0x40.. the box centre,
 * then size and centre are trimmed per actor kind and model group (a smaller footprint for most actors, a lower
 * centre for kinds 9/0x36/0x18, ...) and the body's reach (+0x50) is set from the footprint. The numbers are the
 * original's (verified from the disassembly); what each trim means is open. */
#include "body.h"
#include "actor_kind.h"

#define B(a) ((Body *)(a)->body)
#define scale_half(b, f) ((b)->box_half_x *= (f), (b)->box_half_z *= (f))

void actor_body_shape(Actor *actor)
{
    int clamped = 0;
    float *size = &actor->box_size_x;
    float *half = &B(actor)->box_half_x;

    half[0] = size[0];
    half[1] = size[1];
    half[2] = size[2];
    if (actor->anim) {
        int group = actor->anim->group;
        if (group < 7)
            goto centre;
        if (group >= 96)
            goto centre;
        if (group == 54)
            goto centre;
        if (group == 55)
            goto centre;
        if (group == 56)
            goto centre;
        if (group == 94)
            goto centre;
        if (group == 90)
            goto centre;
        if (B(actor)->box_half_x > 1.75f)
            B(actor)->box_half_x = 1.75f;
        if (B(actor)->box_half_z > 1.75f)
            B(actor)->box_half_z = 1.75f;
        clamped = 1;
    }
centre:
    {
        float *cp = &actor->box_centre_x;
        float *cent = &B(actor)->centre.x;
        float tenth = 0.1f;

        cent[0] = cp[0];
        cent[1] = cp[1];
        cent[2] = cp[2];
        if (actor->kind == 9 || actor->kind == KIND_IRIS_DOOR || actor->kind == KIND_WATER) {
            B(actor)->centre.y = B(actor)->centre.y - (B(actor)->step * 0.5f - tenth);
        } else if (actor->anim && actor->anim->group == 16) {
            B(actor)->step = 0.5f;
            B(actor)->centre.y = B(actor)->centre.y - 0.25f;
        } else {
            B(actor)->centre.y = tenth;
            B(actor)->step = B(actor)->step - tenth;
        }
        if (actor->kind == KIND_PLATFORM) {
            B(actor)->box_half_x *= 0.5f;
            B(actor)->box_half_z *= 0.5f;
            actor->height = 2.0f;
            B(actor)->step = 2.0f;
        } else {
            if (actor->kind == KIND_PLAYER)
                goto half_scale;
            if (actor->anim && (unsigned int)(actor->anim->group - 141) < 2) {
                actor->box_size_z = actor->box_size_z - 0.6f;
                goto after_trim;
            }
            if (actor->kind == 9 || actor->kind == KIND_IRIS_DOOR ||
                actor->kind == KIND_WATER || actor->kind == KIND_INVISIBLE_DOOR)
                goto half_scale;
            scale_half(B(actor), 0.375f);
            goto after_trim;
half_scale:
            scale_half(B(actor), 0.5f);
        }
after_trim:
        if (actor->type == 0x66) {
            B(actor)->radius = vu0_sqrt(actor->box_size_x * actor->box_size_x +
                                        size[1] * size[1] + size[2] * size[2]) * 0.35f;
        } else {
            /* nudge: holding box_half_x across h.z keeps h.z in $f0 and h.x in $f2 as in the original */
            float hx = B(actor)->box_half_x;
            RwV3d h;
            float t[4] __attribute__((aligned(16)));
            float *pa = t;
            float r;

            h.z = B(actor)->box_half_z;
            h.y = 0.0f;
            h.x = hx;
            pa[0] = h.x;
            pa[1] = h.y;
            pa[2] = h.z;
            __asm__ __volatile__(
                "lqc2 $vf5, 0(%1)\n\t"
                "vmul.xyz $vf4, $vf5, $vf5\n\t"
                "vaddy.x $vf4, $vf4, $vf4\n\t"
                "vaddz.x $vf4, $vf4, $vf4\n\t"
                "vsqrt Q, $vf4x\n\t"
                "vwaitq\n\t"
                "cfc2 $2, $vi22\n\t"
                "mtc1 $2, %0"
                : "=f"(r) : "r"(pa));
            B(actor)->radius = r;
            if (clamped && B(actor)->radius > 0.8f)
                B(actor)->radius = 0.8f;
        }
        if ((unsigned int)(actor->kind - KIND_PLAYER) < 2) {
            B(actor)->step = B(actor)->step - 0.27f;
            B(actor)->centre.y = B(actor)->centre.y + 0.27f;
        } else if (actor->kind == KIND_CREATURE) {
            int model = actor->model;
            B(actor)->centre.y = B(actor)->centre.y + 0.2f;
            if (model != 64 && model != 67 && model != 17)
                B(actor)->step = B(actor)->step - 0.2f;
            if ((unsigned int)(model - 71) < 4)
                B(actor)->centre.y = B(actor)->centre.y + 0.1f;
        }
    }
}
