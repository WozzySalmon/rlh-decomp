/* sound_out_of_range 0x15da18: UNCHECKED (match_check.py: NO MATCH, 129 words differ, ours 218 words, original
 * 224; the second extraction of the bits reuses the first's value where the original computes it again, and the
 * distance read through the len array is forwarded where the original reloads it (the volatile cast in its macro
 * went); 2026-11-20: was a forced match, its empty asm and a volatile cast dropped by the owner's rule of
 * 2026-11-19).
 * The forced
 * match's notes: the 64-bit flags word with two kind extractions, a shared clamp temporary and the split zero-
 * voice tail reproduce the original's blocks.
 * The voice's distance from the listener against its audible range, giving an
 * attenuation 0..1 by the voice's falloff kind (bits_84 bits 28-29: 1 a straight line from 0.2 of the range, 0 and
 * 2/3 a power-of-two curve, the latter two measured from the far end); returns 1 when that is 0 (too far to hear),
 * or for a null voice. */
#include "sound.h"
#include "system.h"


typedef struct {
    float x, y, z, w;
} P4 __attribute__((aligned(8)));

int sound_out_of_range(SoundVoice *v)
{
    float g = 0.0f;

    if (v != 0) {
        float range, knee, t;
        unsigned long long bits, bits2;
        unsigned int flag;
        unsigned int kind;
        P4 a = { sound_listener_position.x, sound_listener_position.y, sound_listener_position.z, g };
        P4 b = { v->position.x, v->position.y, v->position.z, g };
        float len[4] __attribute__((aligned(16))) = { 0.0f, 0.0f, 0.0f, 0.0f };
#define DIST (*(float *)&len[3])

        __asm__ __volatile__(
            "lqc2 $vf1, 0(%2)\n\t"
            "lqc2 $vf2, 0(%1)\n\t"
            "vsub.xyzw $vf3, $vf1, $vf2\n\t"
            "vmul.xyzw $vf5, $vf3, $vf3\n\t"
            "vaddy.x $vf5, $vf5, $vf5\n\t"
            "vaddz.x $vf5, $vf5, $vf5\n\t"
            "vsqrt Q, $vf5x\n\t"
            "vwaitq\n\t"
            "vmulq.w $vf4, $vf0, Q\n\t"
            "vdiv Q, $vf0w, $vf4w\n\t"
            "vwaitq\n\t"
            "vmulq.xyzw $vf3, $vf3, Q\n\t"
            "sqc2 $vf4, 0(%0)"
            : : "r"(len), "r"(&a), "r"(&b) : "memory");
        bits = *(unsigned long long *)&v->bits_80;

        flag = (unsigned int)(bits >> 62) & 1;
        if (flag)
            range = (float)(unsigned char)(v->bits_88 >> 24);
        else
            range = (float)sound_system.default_range;
        kind = (unsigned int)(bits >> 60) & 3;
        if (kind != 1)
            knee = range / 10.0f;
        else
            knee = range * 0.2f;

        bits2 = bits;
        kind = (unsigned int)(bits2 >> 60) & 3;
        if (kind == 1) {
            if (range <= DIST) {
                g = 0.0f;
            } else if (DIST < knee) {
                g = 1.0f;
            } else {
                float aa = -1.0f / (range * 0.8f);

                g = aa * DIST + (-aa) * range;
                if (g < 0.0f)
                    t = 0.0f;
                else if (1.0f < g)
                    t = 1.0f;
                else
                    t = g;
                g = t;
            }
        } else if (kind == 0) {
            if (DIST < knee) {
                g = 1.0f;
            } else if (range < DIST) {
                g = 0.0f;
            } else {
                if (1.0f < 1.0f / powf(2.0f, DIST / knee - 1.0f))
                    g = 1.0f;
                else
                    g = 1.0f / powf(2.0f, DIST / knee - 1.0f);
                if (g < 0.0f)
                    t = 0.0f;
                else if (1.0f < g)
                    t = 1.0f;
                else
                    t = g;
                g = t;
            }
        } else {
            if (range < DIST) {
                g = 0.0f;
            } else {
                g = 1.0f - 1.0f / powf(2.0f, (range - DIST) / knee);
                if (g < 0.0f)
                    t = 0.0f;
                else if (1.0f < g)
                    t = 1.0f;
                else
                    t = g;
                g = t;
            }
        }
#undef DIST
    }
    if (0.0f < g)
        return 0;
    return 1;
}
