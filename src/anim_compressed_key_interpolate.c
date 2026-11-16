/* anim_compressed_key_interpolate 0x1d2578: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the
 * key fields' loads pipelined two ahead of their stores (empty asm between the statements), their temps pinned to
 * the original's registers, out in t1).
 * Blends two compressed keys at time `t` on VU0 (shorter arc, quaternion normalised) and packs the result with the
 * time into `out`. */
#include "animkey.h"

void anim_compressed_key_interpolate(CompressedKey *out, CompressedKey *a, CompressedKey *b, float t)
{
    register CompressedKey *o __asm__("$9");   /* nudge: the original keeps out in t1, freeing a0 */
    int v[24] __attribute__((aligned(16)));
    register int flag __asm__("$2");   /* nudge: the original tests the VU0 flag bit in v0 */
    register int q0 __asm__("$2");   /* nudge: the original unpacks quat[0] into v0 */
    register int q1 __asm__("$3");   /* nudge: and quat[1] into v1 */
    int q2, q3, q4, q5, q6;
    float ta, tb;
    float f16, f20, f21;
    register float f17 __asm__("$f0");   /* nudge: the original keeps 1/1024 in $f0 */

    /* the a and b key fields, each read a few instructions before it is stored (the original's registers) */
    register int qa0 __asm__("$3");   /* nudge: the original reads quat[0], quat[3] and trans[2] of a in v1 */
    register int qa1 __asm__("$7");   /* nudge: and quat[1] of a in a3 */
    register int qa2 __asm__("$2");   /* nudge: quat[2] and trans[1] of a in v0 */
    register int qa3 __asm__("$4");   /* nudge: trans[0] of a in a0 */
    register int qb0 __asm__("$2");   /* nudge: quat[0], quat[3] and trans[2] of b in v0 */
    register int qb1 __asm__("$3");   /* nudge: quat[1] and trans[0] of b in v1 */
    register int qb2 __asm__("$4");   /* nudge: quat[2] and trans[1] of b in a0 */

    qa0 = a->quat[0];
    qa1 = a->quat[1];
    o = out;
    v[0] = qa0;
    f16 = 1.0f / 16384.0f;
    qa2 = a->quat[2];
    v[1] = qa1;
    __asm__ __volatile__("" : : "r"(qa1));   /* nudge: pins qa1 to $7 as the original */
    qa0 = a->quat[3];
    v[2] = qa2;
    qa3 = a->trans[0];
    v[3] = qa0;
    __asm__ __volatile__("" : : "r"(qa0));   /* nudge: pins qa0 to $3 as the original */
    qa2 = a->trans[1];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    v[4] = qa3;
    qa0 = a->trans[2];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    v[5] = qa2;
    ta = a->time;
    v[6] = qa0;
    qb0 = b->quat[0];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    *(float *)&v[7] = ta;
    f17 = 1.0f / 1024.0f;
    qb1 = b->quat[1];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    v[8] = qb0;
    qb2 = b->quat[2];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    v[9] = qb1;
    qb0 = b->quat[3];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    v[10] = qb2;
    qb1 = b->trans[0];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    v[11] = qb0;
    qb2 = b->trans[1];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    v[12] = qb1;
    qb0 = b->trans[2];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    v[13] = qb2;
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    tb = b->time;
    v[14] = qb0;
    *(float *)&v[15] = tb;
    *(float *)&v[16] = f16;
    *(float *)&v[17] = f17;
    v[18] = 0;
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    f20 = 16384.0f;
    *(float *)&v[19] = t;
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    f21 = 1024.0f;
    *(float *)&v[20] = f20;
    *(float *)&v[21] = f21;
    v[22] = 0;
    v[23] = 0;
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
        "andi %0, %0, 0x80\n\t"
        "beq %0, $0, 1f\n\t"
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
        "sqc2 $vf6, 16(%1)\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vftoi0.xyzw $vf5, $vf5\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%1)\n\t"
        ".set pop"
        : "=r"(flag) : "r"(v), "r"(o) : "memory");

    q0 = v[0];
    q1 = v[1];
    q2 = v[2];
    q3 = v[3];
    q4 = v[4];
    q5 = v[5];
    q6 = v[6];
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    o->time = t;
    o->quat[0] = q0;
    o->quat[1] = q1;
    o->quat[2] = q2;
    o->quat[3] = q3;
    o->trans[0] = q4;
    o->trans[1] = q5;
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    o->trans[2] = q6;
}
