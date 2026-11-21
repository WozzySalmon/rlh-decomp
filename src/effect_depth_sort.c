/* effect_depth_sort 0x17d468: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the camera
 * vector is negated by a copy loop and one vmulx, the effect matrix loads once per effect, the flag test is a
 * 64-bit load, the saved word and res share a memory local, and sorted is read as an int).
 * For the effects from `first` on (along the active list, or the other chain when walk_other), moves each particle
 * into view space on VU0 (the effect's matrix and scale when its flag bit 0 is set), takes its depth along the
 * camera's at vector, and lists those with depth >= threshold in effect_system.sorted (depth, particle), marking
 * their textures used. Returns the count (verified).
 * Shape (verified by the match): the negated camera position vector (matrix row 3) is copied by a count-down
 * loop and multiplied by -1.0 held in res[0] (one vmulx); the at vector (row 2) is read straight into $vf20; the
 * effect's matrix is loaded once per effect, before its particle loop; the flag test reads the 64-bit word at +0x68
 * (the flags are its top half-word, bit 48); the particle's word at +0x2c is saved in a local that lives in memory
 * beside res (the vector store overwrites it); `sorted` is read as an int, which keeps the original's order of
 * loads and stores (a pointer-typed load is scheduled above the texture flag store); the depth is read once
 * into a local before the texture's used bit is set (2026-11-21: since that bit is a one-bit field, its store
 * would otherwise make GCC read res[2] again).
 * The original keeps the counter at $t3, so its every exit leaves $t3 = count (0 on the empty entry); the draw's
 * sprintf later spills that $t3 into a packet pad word (swap_check, 2026-11-12: build/pass2/eds1). The file had a
 * pin for it; without the pin it still matches (clean-up pass, 2026-11-16), so $t3 is the same. */
#include "effect.h"

#define EFFECT_FLAG(e) (*(unsigned long *)&(e)->section & (1UL << 48))

int effect_depth_sort(float threshold, EffectInstance *first, RwMatrix *camera, long walk_other)
{
    EffectInstance *e = first;
    float neg[4] __attribute__((aligned(16)));
    struct {
        float res[4];
        int saved;
    } L __attribute__((aligned(16)));
    float *c = (float *)camera;
    float *cp;
    float *np;
    int i;
    Particle *p;
    DepthEntry *d;
    /* nudge: the counter lives in $t3 as in the original (see the comment at the top) */
    int count = 0;

    np = neg;
    i = 3;
    cp = c + 12;
    do {
        *np++ = *cp++;
    } while (--i != -1);
    L.res[0] = -1.0f;
    __asm__ __volatile__("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvmulx.xyzw $vf3, $vf1, $vf2\n\tsqc2 $vf3, 0(%0)"
                         : : "r"(neg), "r"(L.res) : "memory");
    neg[3] = 0.0f;
    __asm__ __volatile__("lqc2 $vf20, 0(%0)\n\tlqc2 $vf21, 0(%1)" : : "r"(c + 8), "r"(neg) : "memory");
    while (e != 0) {
        p = e->particles;
        if (EFFECT_FLAG(e)) {
            __asm__ __volatile__(
                "lqc2 $vf15, 0(%0)\n\t"
                "lqc2 $vf16, 16(%0)\n\t"
                "lqc2 $vf17, 32(%0)\n\t"
                "lqc2 $vf18, 48(%0)\n\t"
                "lqc2 $vf19, 0(%1)"
                : : "r"(e), "r"((char *)e + 80) : "memory");
        }
        while (p != 0) {
            L.saved = p->frame_offset;
            __asm__ __volatile__("lqc2 $vf1, 0(%0)" : : "r"(p) : "memory");
            if (EFFECT_FLAG(e)) {
                __asm__ __volatile__(
                    "vmulx.xyzw $vf1, $vf1, $vf19\n\t"
                    "vadda.xyzw ACC, $vf18, $vf0\n\t"
                    "vmaddax.xyzw ACC, $vf15, $vf1\n\t"
                    "vmadday.xyzw ACC, $vf16, $vf1\n\t"
                    "vmaddz.xyzw $vf1, $vf17, $vf1" : : : "memory");
            }
            __asm__ __volatile__(
                "vadd.xyzw $vf2, $vf21, $vf1\n\t"
                "vmul.xyzw $vf3, $vf20, $vf2\n\t"
                "vaddx.z $vf4, $vf3, $vf3\n\t"
                "vaddy.z $vf4, $vf4, $vf3\n\t"
                "sqc2 $vf1, 0(%0)\n\t"
                "sqc2 $vf4, 0(%1)"
                : : "r"((char *)p + 32), "r"(L.res) : "memory");
            p->frame_offset = L.saved;
            if (threshold <= L.res[2]) {
                float depth = L.res[2];   /* read once, before the flag store (the original keeps it in $f0) */
                int tex = p->frames->textures[p->frame];

                effect_system.textures[tex].used = 1;
                d = (DepthEntry *)(count * 8 + *(int *)&effect_system.sorted);
                d->depth = depth;
                d->particle = p;
                count++;
            }
            p = p->next;
        }
        if (walk_other != 0)
            e = e->sort_next;
        else
            e = e->next;
    }
    return count;
}
