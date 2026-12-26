/* anim_compressed_key_interpolate 0x1d2578: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since
 * the block on the stack is volatile and plain statements give every word).
 * Blends two compressed keys at time `t` on VU0 (shorter arc, quaternion normalised) and packs the
 * result with the time into `out`: the two keys are widened into a block on the stack, where the VU0 code reads them and
 * leaves the result. The block is `volatile`, probably the original's own (inferred; GPT-6.3 Astra's ruling,
 * 2026-12-26): seven of its words are read back whole for a halfword each, which GCC narrows when it is not. */
#include "animkey.h"

void anim_compressed_key_interpolate(CompressedKey *out, CompressedKey *a, CompressedKey *b, float t)
{
    volatile KeyBlend v;
    int flag;

    v.a.quat[0] = a->quat[0];
    v.a.quat[1] = a->quat[1];
    v.a.quat[2] = a->quat[2];
    v.a.quat[3] = a->quat[3];
    v.a.trans[0] = a->trans[0];
    v.a.trans[1] = a->trans[1];
    v.a.trans[2] = a->trans[2];
    v.a.time = a->time;
    v.b.quat[0] = b->quat[0];
    v.b.quat[1] = b->quat[1];
    v.b.quat[2] = b->quat[2];
    v.b.quat[3] = b->quat[3];
    v.b.trans[0] = b->trans[0];
    v.b.trans[1] = b->trans[1];
    v.b.trans[2] = b->trans[2];
    v.b.time = b->time;
    v.quat_step = 1.0f / 16384.0f;
    v.trans_step = 1.0f / 1024.0f;
    v.zero = 0.0f;
    v.time = t;
    v.quat_steps = 16384.0f;
    v.trans_steps = 1024.0f;
    v.zeros[0] = 0.0f;
    v.zeros[1] = 0.0f;
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "lqc2 $vf1, 0(%1)\n\t"
        "lqc2 $vf3, 32(%1)\n\t"
        "lqc2 $vf10, 64(%1)\n\t"
        "lqc2 $vf2, 16(%1)\n\t"
        "vitof0.xyzw $vf1, $vf1\n\t"
        "vitof0.xyzw $vf3, $vf3\n\t"
        "lqc2 $vf4, 48(%1)\n\t"
        "lqc2 $vf11, 80(%1)\n\t"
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
        "cfc2 %0, $vi17\n\t"
        ".set pop"
        : "=r"(flag) : "r"(&v) : "memory");
    if (flag & 0x80)
        __asm__ __volatile__("vsub.xyzw $vf3, $vf30, $vf3");
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "vaddax.xyzw ACC, $vf1, $vf0\n\t"
        "vmaddaq.xyzw ACC, $vf3, Q\n\t"
        "vmsubq.xyzw $vf5, $vf1, Q\n\t"
        "vsub.xyzw $vf9, $vf4, $vf2\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vmul.xyzw $vf7, $vf5, $vf5\n\t"
        "vadda.xyzw ACC, $vf2, $vf0\n\t"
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
        : : "r"(&v) : "memory");

    out->quat[0] = v.a.quat[0];
    out->quat[1] = v.a.quat[1];
    out->quat[2] = v.a.quat[2];
    out->quat[3] = v.a.quat[3];
    out->trans[0] = v.a.trans[0];
    out->trans[1] = v.a.trans[1];
    out->trans[2] = v.a.trans[2];
    out->time = t;
}
