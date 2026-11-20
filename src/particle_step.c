/* particle_step 0x17e208: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 147 words, original 147; one
 * stack save of f22 is scheduled three words earlier than the original's; 2026-11-20: was a forced match, its
 * empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the flags shift and mask are
 * split into two statements, which puts the flags in v1 and the velocity pointer in a1, and a barrier keeps the
 * step store after v[2].
 * advances one particle by the step: its size from the definition's curve at its age, then (VU0) the drag and
 * gravity acceleration applied to velocity and position, then its frame, and the life counts down (verified). */
#include "effect.h"

void particle_step(Particle *p, float step)
{
    ParticleDef *def;
    float ratio, size;
    float v[4] __attribute__((aligned(16)));
    unsigned int flags, kind;
    int count;

    if (p->life <= 0.0f) {
        p->life = 0.0f;
        return;
    }
    ratio = 1.0f - p->life / p->life_total;
    def = p->def;
    size = curve_scalar(&def->size_curve, ratio) * p->base_size;
    p->size = size;
    if (size < 0.0f)
        p->size = 0.0f;
    v[0] = p->size;
    v[1] = def->drag;
    v[2] = -def->gravity * 4.9f;
    v[3] = step;
    __asm__ __volatile__("lqc2 $vf1, %0" : "=m"(*(Vec4f *)v) : "0"(*(Vec4f *)v) : "memory");
    v[0] = 0.5f;
    __asm__ __volatile__(
        "lqc2 $vf2, %0\n\t"
        "lqc2 $vf3, 0(%2)\n\t"
        "lqc2 $vf4, 0(%3)"
        : "=m"(*(Vec4f *)v) : "0"(*(Vec4f *)v), "r"(&p->position), "r"(&p->velocity) : "memory");
    /* vf5.x: the size factor: x*x*y, x*y or x (vf1 = size, drag, gravity term, step) */
    flags = def->flags;
    kind = flags >> 3;
    kind &= 3;
    if (kind == 2)
        __asm__ __volatile__("vmulx.x $vf5, $vf1, $vf1\n\tvmuly.x $vf5, $vf5, $vf1");
    else if (kind == 1)
        __asm__ __volatile__("vmuly.x $vf5, $vf1, $vf1");
    else
        __asm__ __volatile__("vmove.x $vf5, $vf1");
    kind = flags >> 1;
    kind &= 3;
    if (kind != 0) {
        __asm__ __volatile__(
            "vmul.xyzw $vf6, $vf4, $vf4\n\t"
            "vaddy.x $vf6, $vf6, $vf6\n\t"
            "vaddz.x $vf6, $vf6, $vf6");
        if (kind == 1)
            __asm__ __volatile__(
                "vsqrt Q, $vf6x\n\t"
                "vaddw.x $vf6, $vf0, $vf0\n\t"
                "vwaitq\n\t"
                "vmulq.x $vf6, $vf6, Q");
        __asm__ __volatile__("vmulx.x $vf6, $vf5, $vf6");
    } else {
        __asm__ __volatile__("vmove.x $vf6, $vf5");
    }
    __asm__ __volatile__(
        "vsub.x $vf6, $vf0, $vf6\n\t"
        "vmulx.xyz $vf7, $vf4, $vf6\n\t"
        "vaddz.y $vf7, $vf7, $vf1\n\t"
        "vmulx.w $vf8, $vf1, $vf5\n\t"
        "vsub.w $vf8, $vf0, $vf8\n\t"
        "vdiv Q, $vf0w, $vf8w\n\t"
        "vwaitq\n\t"
        "vmulq.w $vf8, $vf0, Q\n\t"
        "vmulw.xyzw $vf7, $vf7, $vf8\n\t"
        "vmulw.xyzw $vf9, $vf7, $vf1\n\t"
        "vmulw.x $vf8, $vf2, $vf1\n\t"
        "vmulx.xyzw $vf7, $vf9, $vf8\n\t"
        "vadd.xyz $vf3, $vf7, $vf3\n\t"
        "vmulw.xyzw $vf7, $vf4, $vf1\n\t"
        "vadd.xyz $vf3, $vf7, $vf3\n\t"
        "vadd.xyz $vf4, $vf9, $vf4\n\t"
        "sqc2 $vf3, 0(%0)\n\t"
        "sqc2 $vf4, 0(%1)"
        : : "r"(&p->position), "r"(&p->velocity) : "memory");
    count = p->frames->count;
    if (flags & 0x20) {
        p->frame = (int)(ratio * (float)count);
    } else {
        p->frame = (p->frame_offset + (int)((p->life_total - p->life) * def->frame_rate)) % (unsigned int)count;
    }
    p->life = p->life - step;
    if (p->life < 0.0f)
        p->life = 0.0f;
}
