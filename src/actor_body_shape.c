/* actor_body_shape 0x18cd10: UNCHECKED (match_check.py: NO MATCH, 100 words differ, ours 245 words, original 245;
 * the actor stays in a0 and the size base in t1 instead of the original's a2/t2, so the constants, the clamped
 * flag and the radius-vector schedule use other registers).
 * 2026-11-20: was a forced match, its six register pins
 * dropped by the owner's rule of 2026-11-19. The original's instruction count is restored without pins by
 * reading the body through a->body where the second copy was and leaving $2 out of the VU0 asm's clobbers.
 * Fits the actor's collision body to its box: body +0x30/+0x34/+0x38 take the box size,
 * +0x40.. the box centre, then size and centre are trimmed per actor kind and model group (a smaller footprint for
 * most actors, a lower centre for kinds 9/0x36/0x18, ...) and the body's reach (+0x50) is set from the footprint.
 * The numbers are the original's (verified from the disassembly); what each trim means is open. */
#include "body.h"
#include "actor_kind.h"

#define scale_half(b, f) ((b)->box_half_x *= (f), (b)->box_half_z *= (f))

#define cent ((float *)group)

void actor_body_shape(Actor *actor)
{
    Actor *a;
    float *size;
    Body *b;
    int clamped;
    AnimState *an;
    float *half;
    int group;
    int cmp;
    int range = 9;
    float sx;
    float tenth = 0.1f;

    a = actor;
    size = &a->box_size_x;
    sx = a->box_size_x;
    clamped = 0;
    b = (Body *)a->body;
    an = a->anim;
    half = &((Body *)a->body)->box_half_x;
    *half = sx;
    half[1] = size[1];
    half[2] = size[2];
    if (!an)
        goto centre;
    {
        group = an->group;

        if (group < 7)
            goto centre;
        if (group >= 96)
            goto centre;
        cmp = 54;
        if (group == cmp) goto centre;
        cmp = 55;
        if (group == cmp) goto centre;
        cmp = 56;
        if (group == cmp) goto centre;
        cmp = 94;
        if (group == cmp) goto centre;
        cmp = 90;
        if (group == cmp) goto centre;
        if (((Body *)a->body)->box_half_x > 1.75f)
            ((Body *)a->body)->box_half_x = 1.75f;
        if (b->box_half_z > 1.75f)
            b->box_half_z = 1.75f;
        clamped = 1;
    }
centre:
    {
        float *cp;
        int kind;
        int kind2;
        int nine;
        float cy;
        float cz;
        float cx;

        cp = &a->box_centre_x;
        cx = a->box_centre_x;
        group = (int)&b->centre.x;
        kind = actor->kind;
        b->centre.x = cx;
        nine = 9;
        kind2 = a->kind;
        cy = cp[1];
        b->centre.y = cy;
        cz = cp[2];
        b->centre.z = cz;
        if (kind == nine || kind == KIND_IRIS_DOOR || kind == KIND_WATER)
            b->centre.y = b->centre.y - (b->step * 0.5f - tenth);
        else if (a->anim && an->group == 16) {
            float y = ((Body *)a->body)->centre.y;

            ((Body *)a->body)->step = 0.5f;
            ((Body *)a->body)->centre.y = y - 0.25f;
        } else {
            float h = b->step;

            b->centre.y = tenth;
            b->step = h - tenth;
        }
        if (kind2 == KIND_PLATFORM) {
            ((Body *)a->body)->box_half_x *= 0.5f;
            b->box_half_z *= 0.5f;
            a->height = 2.0f;
            b->step = 2.0f;
        } else {
            if (kind == KIND_PLAYER)
                goto half;
            if (a->anim && (unsigned int)(an->group - 141) < 2) {
                a->box_size_z = a->box_size_z - 0.6f;
                goto after_trim;
            }
            range = 9;
            if (kind2 == range || kind == KIND_IRIS_DOOR || kind == KIND_WATER)
                goto half;
            if (kind == KIND_INVISIBLE_DOOR)
                goto half;
            goto three_eighths;
three_eighths:
            scale_half(b, 0.375f);
            goto after_trim;
half:
            scale_half(b, 0.5f);
        }
after_trim:
        {
            if (a->type != 0x66)
                goto radius_vector;
            ((Body *)a->body)->radius = vu0_sqrt(a->box_size_x * a->box_size_x + size[1] * size[1] +
                                  size[2] * size[2]) * 0.35f;
            goto radius_done;
radius_vector:
            {
                float hz = b->box_half_z;
                RwV3d h;
                float t[4] __attribute__((aligned(16)));
                float *pa = t;
                float r;

                h.x = ((Body *)a->body)->box_half_x;
                h.y = 0.0f;
                h.z = hz;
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
                ((Body *)a->body)->radius = r;
                if (clamped && ((Body *)a->body)->radius > 0.8f)
                    ((Body *)a->body)->radius = 0.8f;
            }
radius_done:
            ;
        }
        range = kind2 - KIND_PLAYER;
        if ((unsigned int)range < 2) {
            b->step = b->step - 0.27f;
            b->centre.y = b->centre.y + 0.27f;
        } else if (kind == KIND_CREATURE) {
            int model = a->model;

            b->centre.y = b->centre.y + 0.2f;
            if (model != 64 && model != 67 && model != 17)
                ((Body *)a->body)->step = ((Body *)a->body)->step - 0.2f;
            range = model - 71;
            if ((unsigned int)range < 4)
                b->centre.y = b->centre.y + 0.1f;
        }
    }
}
