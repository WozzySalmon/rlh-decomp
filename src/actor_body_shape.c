/* actor_body_shape 0x18cd10: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the box_half_z load sits at the start of the radius-vector arm, so the delay-slot filler steals it into a branch-likely (bnel) as the original has).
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
    register Actor *a asm("$6");
    register float *size asm("$10");
    register Body *b asm("$5");
    register int clamped asm("$13");
    register AnimState *an asm("$8");
    register float *half asm("$2");
    register Body *b2 asm("$9");
    register AnimState *an2 asm("$12");
    register int group asm("$3");
    register int cmp asm("$2");
    register int range asm("$2");
    register float sx asm("$f1");
    float tenth;

    a = actor;
    sx = a->box_size_x;
    size = &a->box_size_x;
    asm volatile("" : : "r"(size) : "memory");  /* nudge: keep the base of the size fields in t2 */
    b = (Body *)a->body;
    clamped = 0;
    an = a->anim;
    b->box_half_x = sx;
    asm volatile("" : : : "memory");  /* nudge: store before the base is built */
    half = &b->box_half_x;
    b2 = b;
    an2 = an;
    asm volatile("" : : "r"(b2), "r"(an2) : "memory");  /* nudge: keep the two base copies */
    half[1] = size[1];
    half[2] = size[2];
    if (!an)
        goto centre;
    {
        group = an->group;

        cmp = group < 7;
        if (cmp)
            goto centre;
        cmp = group < 96;
        if (!cmp)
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
        if (b->box_half_x > 1.75f)
            b->box_half_x = 1.75f;
        if (b->box_half_z > 1.75f)
            b->box_half_z = 1.75f;
        clamped = 1;
    }
centre:
    {
        register float *cp asm("$2");
        register int kind asm("$7");
        register int kind2 asm("$11");
        register int nine asm("$4");
        register float cy asm("$f0");
        register float cz asm("$f1");
        register float cx asm("$f0");

        cx = a->box_centre_x;
        asm volatile("" : : "f"(cx));  /* nudge: load centre x first */
        cp = &a->box_centre_x;
        group = (int)&b->centre.x;  /* nudge: reuse v1 as the centre base */
        asm volatile("" : : "r"(cent));  /* nudge: build the centre base before the kind load */
        kind = a->kind;
        asm volatile("" : : "r"(kind));  /* nudge: load the kind before the store */
        b->centre.x = cx;
        asm volatile("" : : : "memory");  /* nudge: finish the first centre store */
        nine = 9;
        asm volatile("" : : "r"(nine));  /* nudge: kind 9 before the copy and constant */
        kind2 = kind;
        tenth = 0.1f;
        asm volatile("" : : "r"(kind2), "f"(tenth));  /* nudge: copy the kind, then the constant */
        cy = cp[1];
        cent[1] = cy;
        asm volatile("" : : : "memory");  /* nudge: the loads and stores alternate */
        cz = cp[2];
        cent[2] = cz;
        if (kind == nine || kind == KIND_IRIS_DOOR || kind == KIND_WATER)
            b->centre.y = b->centre.y - (b->step * 0.5f - tenth);
        else if (an2 && an->group == 16) {
            float y = b2->centre.y;

            b2->step = 0.5f;
            b2->centre.y = y - 0.25f;
        } else {
            float h = b->step;

            b->centre.y = tenth;
            b->step = h - tenth;
        }
        if (kind2 == KIND_PLATFORM) {
            b->box_half_x *= 0.5f;
            b->box_half_z *= 0.5f;
            a->height = 2.0f;
            b->step = 2.0f;
        } else {
            if (kind == KIND_PLAYER)
                goto half;
            if (an2 && (unsigned int)(an->group - 141) < 2) {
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
            b->radius = vu0_sqrt(a->box_size_x * a->box_size_x + size[1] * size[1] +
                                  size[2] * size[2]) * 0.35f;
            goto radius_done;
radius_vector:
            {
                register float hz asm("$f0") = b->box_half_z;
                RwV3d h;
                float t[4] __attribute__((aligned(16)));
                register float *pa asm("$2") = t;
                float r;

                asm volatile("" : : "r"(pa));  /* nudge: keep the vector's base in v0 */
                h.x = b->box_half_x;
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
                    : "=f"(r) : "r"(pa) : "$2");
                b->radius = r;
                if (clamped && b->radius > 0.8f)
                    b2->radius = 0.8f;
            }
radius_done:
            ;
        }
        range = kind2 - KIND_PLAYER;
        if ((unsigned int)range < 2) {
            b->step = b->step - 0.27f;
            b->centre.y = b->centre.y + 0.27f;
        } else if (kind == KIND_CREATURE) {
            register int model asm("$4") = a->model;

            b->centre.y = b->centre.y + 0.2f;
            if (model != 64 && model != 67 && model != 17)
                b2->step = b2->step - 0.2f;
            range = model - 71;
            if ((unsigned int)range < 4)
                b->centre.y = b->centre.y + 0.1f;
        }
        (void)kind2;
        (void)b2;
        (void)an2;
    }
}
