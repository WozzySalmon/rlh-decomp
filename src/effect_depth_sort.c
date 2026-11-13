/* effect_depth_sort 0x17d468: UNCHECKED (match_check.py: NO MATCH, 101 word(s) differ, ours 101 words, original 105;
 * the original negates the camera's at vector with a scalar copy loop and one vmulx where ours uses neg.s, and it
 * keeps the counter in $t3 and the particle in $a3 where ours keeps them elsewhere; the VU0 matrix setup and the
 * particle loop are the other 96 words). For the effects from `first` on (along the active list, or the other chain
 * when walk_other), moves each particle into view space on VU0 (the effect's matrix and scale when its flag bit 0 is
 * set), takes its depth along the camera's at vector, and lists those with depth >= threshold in
 * effect_system.sorted (depth, particle), marking their textures used. Returns the count (verified). */
#include "effect.h"

int effect_depth_sort(float threshold, EffectInstance *e, RwMatrix *camera, long walk_other)
{
    float neg[4] __attribute__((aligned(16)));
    float at[4] __attribute__((aligned(16)));
    float res[4] __attribute__((aligned(16)));
    float *c = (float *)camera;
    int i;
    Particle *p;
    /* nudge: the original keeps the counter at $t3, so its every exit leaves $t3 = count (0 on the empty
     * entry); GCC puts it at $t2 and leaves the caller's $t3 (0x3e0000, a lui page) for the draw's sprintf to
     * spill into a packet pad word (swap_check, 2026-11-12: build/pass2/eds1). No call here, so the caller-saved
     * pin is safe. */
    register int count asm("$11") = 0;

    for (i = 0; i < 4; i++)
        neg[i] = c[12 + i] * -1.0f;
    neg[3] = 0.0f;
    for (i = 0; i < 4; i++)
        at[i] = c[8 + i];
    __asm__ __volatile__("lqc2 $vf20, %0\n\tlqc2 $vf21, %1" : "+m"(at), "+m"(neg));
    while (e != 0) {
        p = e->particles;
        while (p != 0) {
            int saved = p->frame_offset;

            if (e->flags & 1) {
                __asm__ __volatile__(
                    "lqc2 $vf15, 0(%2)\n\t"
                    "lqc2 $vf16, 16(%2)\n\t"
                    "lqc2 $vf17, 32(%2)\n\t"
                    "lqc2 $vf18, 48(%2)\n\t"
                    "lqc2 $vf19, 80(%2)\n\t"
                    "lqc2 $vf1, 0(%1)\n\t"
                    "vmulx.xyzw $vf1, $vf1, $vf19\n\t"
                    "vadda.xyzw ACC, $vf0, $vf18\n\t"
                    "vmaddax.xyzw ACC, $vf15, $vf1\n\t"
                    "vmadday.xyzw ACC, $vf16, $vf1\n\t"
                    "vmaddz.xyzw $vf1, $vf17, $vf1\n\t"
                    "vadd.xyzw $vf2, $vf21, $vf1\n\t"
                    "vmul.xyzw $vf3, $vf20, $vf2\n\t"
                    "vaddx.z $vf4, $vf3, $vf3\n\t"
                    "vaddy.z $vf4, $vf4, $vf3\n\t"
                    "sqc2 $vf1, 32(%1)\n\t"
                    "sqc2 $vf4, 0(%3)"
                    : "+m"(res) : "r"(p), "r"(e), "r"(res) : "memory");
            } else {
                __asm__ __volatile__(
                    "lqc2 $vf1, 0(%1)\n\t"
                    "vadd.xyzw $vf2, $vf21, $vf1\n\t"
                    "vmul.xyzw $vf3, $vf20, $vf2\n\t"
                    "vaddx.z $vf4, $vf3, $vf3\n\t"
                    "vaddy.z $vf4, $vf4, $vf3\n\t"
                    "sqc2 $vf1, 32(%1)\n\t"
                    "sqc2 $vf4, 0(%2)"
                    : "+m"(res) : "r"(p), "r"(res) : "memory");
            }
            p->frame_offset = saved;
            if (threshold <= res[2]) {
                int tex = p->frames->textures[p->frame];

                effect_system.textures[tex].flags |= 1;
                effect_system.sorted[count].depth = res[2];
                effect_system.sorted[count].particle = p;
                count++;
            }
            p = p->next;
        }
        if (walk_other == 0)
            e = e->next;
        else
            e = e->sort_next;
    }
    return count;
}
