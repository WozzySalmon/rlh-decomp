/* actor_body_shape 0x18cd10: fits the actor's collision body to its box: body +0x30/+0x34/+0x38 take the box size, +0x40.. the box centre, then size and centre are trimmed per actor kind and model group (a smaller footprint for most actors, a lower centre for kinds 9/0x36/0x18, ...) and the body's reach (+0x50) is set from the footprint. The numbers are the original's (verified from the disassembly); what each trim means is open. */
#include "body.h"

/* A vector copied member by member, as the original inlines it (verified: the base registers and the folded first
 * store are its words). */
static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* The length of v taken on VU0 as the original does here (verified: lqc2, vmul, vaddy/vaddz, vsqrt; the vector
 * is filled through the pinned pointer, the root comes back through v0). */
static __inline__ float vu0_length(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    register float *pa asm("$2");   /* nudge: the original reaches the vector through v0 */
    float r;

    pa = t;
    pa[0] = v->x; pa[1] = v->y; pa[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa) : "$2", "memory");
    return r;
}

void actor_body_shape(Actor *actor)
{
    Body *body = (Body *)actor->body;
    float *size = &actor->box_size_x;      /* box_size_x, height, box_size_z */
    float *half = &body->box_half_x;       /* box_half_x, step, box_half_z */
    AnimState *anim = actor->anim;
    register Body *b asm("$9");            /* nudge: the original keeps a second body pointer in t1 */
    register AnimState *a asm("$12");      /* nudge: the original keeps a second anim pointer in t4 */
    register int k asm("$11");             /* nudge: the original keeps a second kind in t3 */
    register int kind asm("$7");           /* nudge: the original's kind is in a3 */
    int clamped = 0;
    int group;

    b = body;
    a = anim;
    half[0] = size[0];
    half[1] = size[1];
    half[2] = size[2];
    if (anim) {
        group = anim->group;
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
        if (body->box_half_x > 1.75f)
            body->box_half_x = 1.75f;
        if (body->box_half_z > 1.75f)
            body->box_half_z = 1.75f;
        clamped = 1;
    }
centre:
    v3_copy(&body->centre, (RwV3d *)&actor->box_centre_x);
    kind = actor->kind;
    k = actor->kind;
    {
        float low = 0.1f;

        if (kind == 9 || kind == 0x36 || kind == 0x18) {
            body->centre.y = body->centre.y - (body->step * 0.5f - low);
        } else if (a && anim->group == 16) {
            b->step = 0.5f;
            b->centre.y = b->centre.y - 0.25f;
        } else {
            float h = body->step;

            body->centre.y = low;
            body->step = h - low;
        }
    }
    if (k == 0x3f) {
        body->box_half_x *= 0.5f;
        body->box_half_z *= 0.5f;
        actor->height = 2.0f;
        body->step = 2.0f;
    } else {
        float f;

        if (kind == 5) {
            f = 0.5f;
        } else if (a && (unsigned int)(anim->group - 141) < 2) {
            actor->box_size_z = actor->box_size_z - 0.6f;
            goto after_trim;
        } else if (k == 9 || kind == 0x36 || kind == 0x18 || kind == 0x44) {
            f = 0.5f;
        } else {
            f = 0.375f;
        }
        body->box_half_x *= f;
        body->box_half_z *= f;
    }
after_trim:
    if (actor->type == 0x66) {
        body->radius = vu0_sqrt(size[0] * size[0] + size[1] * size[1] + size[2] * size[2]) * 0.35f;
    } else {
        RwV3d reach;
        float len;

        reach.x = body->box_half_x;
        reach.y = 0.0f;
        reach.z = body->box_half_z;
        len = vu0_length(&reach);
        body->radius = len;
        if (clamped && len > 0.8f)
            b->radius = 0.8f;
    }
    if (k == 5 || k == 6) {
        body->step = body->step - 0.27f;
        body->centre.y = body->centre.y + 0.27f;
    } else if (kind == 7) {
        int model = actor->model;

        body->centre.y = body->centre.y + 0.2f;
        if (model != 64 && model != 67 && model != 17)
            b->step = b->step - 0.2f;
        if ((unsigned int)(model - 71) < 4)
            body->centre.y = body->centre.y + 0.1f;
    }
}
