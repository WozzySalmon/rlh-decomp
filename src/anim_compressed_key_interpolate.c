/* anim_compressed_key_interpolate 0x1d2578: blends two compressed keys at time `t` on VU0 (shorter arc, quaternion normalised) and packs the result with the time into `out`. */
#include "animkey.h"

void anim_compressed_key_interpolate(CompressedKey *out, CompressedKey *a, CompressedKey *b, float t)
{
    int v[24] __attribute__((aligned(16)));

    v[0] = a->quat[0];
    v[1] = a->quat[1];
    v[2] = a->quat[2];
    v[3] = a->quat[3];
    v[4] = a->trans[0];
    v[5] = a->trans[1];
    v[6] = a->trans[2];
    *(float *)&v[7] = a->time;
    v[8] = b->quat[0];
    v[9] = b->quat[1];
    v[10] = b->quat[2];
    v[11] = b->quat[3];
    v[12] = b->trans[0];
    v[13] = b->trans[1];
    v[14] = b->trans[2];
    *(float *)&v[15] = b->time;
    *(float *)&v[16] = 1.0f / 16384.0f;
    *(float *)&v[17] = 1.0f / 1024.0f;
    v[18] = 0;
    *(float *)&v[19] = t;
    *(float *)&v[20] = 16384.0f;
    *(float *)&v[21] = 1024.0f;
    v[22] = 0;
    v[23] = 0;
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "lqc2 $vf1, 0(%0)\n\t"
        "lqc2 $vf3, 32(%0)\n\t"
        "lqc2 $vf10, 64(%0)\n\t"
        "lqc2 $vf2, 16(%0)\n\t"
        "vitof0.xyzw $vf1, $vf1\n\t"
        "vitof0.xyzw $vf3, $vf3\n\t"
        "lqc2 $vf4, 48(%0)\n\t"
        "lqc2 $vf11, 80(%0)\n\t"
        "vmulx.xyzw $vf1, $vf1, $vf10\n\t"
        "vmulx.xyzw $vf3, $vf3, $vf10\n\t"
        "vsub.w $vf5, $vf10, $vf2\n\t"
        "vsub.w $vf6, $vf4, $vf2\n\t"
        "vaddw.xyzw $vf31, $vf0, $vf0\n\t"
        "vmul.xyzw $vf7, $vf1, $vf3\n\t"
        "vitof0.xyz $vf2, $vf2\n\t"
        "vitof0.xyz $vf4, $vf4\n\t"
        "vdiv Q, $vf5w, $vf6w\n\t"
        "vadday.x ACC, $vf7, $vf7\n\t"
        "vmaddaz.x ACC, $vf31, $vf7\n\t"
        "vmaddw.x $vf8, $vf31, $vf7\n\t"
        "vmuly.xyz $vf2, $vf2, $vf10\n\t"
        "vmuly.xyz $vf4, $vf4, $vf10\n\t"
        "vsub.xyzw $vf30, $vf30, $vf30\n\t"
        "vnop\n\t"
        "cfc2 $8, $vi17\n\t"
        "andi $8, $8, 0x80\n\t"
        "beq $8, $0, 1f\n\t"
        "nop\n\t"
        "vsub.xyzw $vf3, $vf30, $vf3\n\t"
        "1:\n\t"
        "vaddax.xyzw ACC, $vf1, $vf0\n\t"
        "vmaddaq.xyzw ACC, $vf3, Q\n\t"
        "vmsubq.xyzw $vf5, $vf1, Q\n\t"
        "vsub.xyzw $vf9, $vf4, $vf2\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vmul.xyzw $vf7, $vf5, $vf5\n\t"
        "vadda.xyzw ACC, $vf0, $vf2\n\t"
        "vmaddq.xyzw $vf6, $vf9, Q\n\t"
        "vnop\n\t"
        "vadday.x ACC, $vf7, $vf7\n\t"
        "vmaddaz.x ACC, $vf31, $vf7\n\t"
        "vmaddw.x $vf7, $vf31, $vf7\n\t"
        "vmuly.xyzw $vf6, $vf6, $vf11\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vrsqrt Q, $vf0w, $vf7x\n\t"
        "vmulx.xyzw $vf5, $vf5, $vf11\n\t"
        "vftoi0.xyzw $vf6, $vf6\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw $vf5, $vf5, Q\n\t"
        "sqc2 $vf6, 16(%0)\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vftoi0.xyzw $vf5, $vf5\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        ".set pop"
        : : "r"(v) : "$8", "memory");
    out->time = t;
    out->quat[0] = v[0];
    out->quat[1] = v[1];
    out->quat[2] = v[2];
    out->quat[3] = v[3];
    out->trans[0] = v[4];
    out->trans[1] = v[5];
    out->trans[2] = v[6];
}
