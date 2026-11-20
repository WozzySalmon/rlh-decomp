/* anim_compressed_key_to_matrix 0x1d2e38: UNCHECKED (match_check.py: NO MATCH, 27 words differ, ours 72 words,
 * original 72; the scheduler groups the halfword loads ahead of the stack stores where the original interleaves
 * each lh with the previous sw (the volatile buffer that kept the order is gone, and its volatile float casts with
 * it; a union for the buffer is as far off); 2026-11-20: was a forced match, its volatile local dropped by the
 * owner's rule of 2026-11-19). The forced match's notes: the stack buffer is volatile (a compiler nudge): its
 * stores keep source order, so each lh is scheduled after the previous sw as in the original.
 * Turns one compressed key (16-bit quaternion and translation) into a matrix on VU0 and marks the matrix's word 3
 * as 2. */
#include "animkey.h"

void anim_compressed_key_to_matrix(KeyMatrix *out, CompressedKey *key)
{
    int v[12] __attribute__((aligned(16)));

    v[0] = key->quat[0];
    v[1] = key->quat[1];
    v[2] = key->quat[2];
    v[3] = key->quat[3];
    v[4] = key->trans[0];
    v[5] = key->trans[1];
    v[6] = key->trans[2];
    *(float *)&v[7] = 1.4142135f;          /* sqrt(2) */
    *(float *)&v[8] = 1.0f / 16384.0f;
    *(float *)&v[9] = 1.0f / 1024.0f;
    *(float *)&v[10] = 16384.0f;
    *(float *)&v[11] = 1024.0f;
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "lqc2 $vf1, 0(%1)\n\t"
        "lqc2 $vf2, 16(%1)\n\t"
        "lqc2 $vf10, 32(%1)\n\t"
        "vaddw.xyz $vf31, $vf0, $vf0\n\t"
        "vmove.w $vf31, $vf0\n\t"
        "vsub.xyzw $vf30, $vf30, $vf30\n\t"
        "vitof0.xyzw $vf1, $vf1\n\t"
        "vitof0.xyz $vf2, $vf2\n\t"
        "vsub.w $vf5, $vf0, $vf0\n\t"
        "vsub.w $vf6, $vf0, $vf0\n\t"
        "vmulx.xyzw $vf1, $vf1, $vf10\n\t"
        "vmuly.xyz $vf2, $vf2, $vf10\n\t"
        "vsub.w $vf7, $vf0, $vf0\n\t"
        "vnop\n\t"
        "vmulw.xyzw $vf3, $vf1, $vf2\n\t"
        "vsub.w $vf2, $vf0, $vf0\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vmulx.xyzw $vf11, $vf3, $vf3\n\t"
        "vmuly.xyzw $vf12, $vf3, $vf3\n\t"
        "vmulz.xyzw $vf13, $vf3, $vf3\n\t"
        "sqc2 $vf2, 48(%0)\n\t"
        "vsubax.z ACC, $vf31, $vf11\n\t"
        "vmsuby.z $vf7, $vf31, $vf12\n\t"
        "vsubax.y ACC, $vf31, $vf11\n\t"
        "vmsubz.y $vf6, $vf31, $vf13\n\t"
        "vsubay.x ACC, $vf31, $vf12\n\t"
        "vmsubz.x $vf5, $vf31, $vf13\n\t"
        "vaddw.y $vf5, $vf11, $vf13\n\t"
        "vsubw.z $vf5, $vf11, $vf12\n\t"
        "vsubw.x $vf6, $vf12, $vf13\n\t"
        "vaddw.z $vf6, $vf12, $vf11\n\t"
        "vaddw.x $vf7, $vf13, $vf12\n\t"
        "vsubw.y $vf7, $vf13, $vf11\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        "sqc2 $vf6, 16(%0)\n\t"
        "sqc2 $vf7, 32(%0)\n\t"
        ".set pop"
        : : "r"(out), "r"((int *)v) : "memory");
    *(int *)&out->row[0][3] = 2;
}
