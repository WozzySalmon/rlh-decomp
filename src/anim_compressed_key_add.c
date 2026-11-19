/* anim_compressed_key_add 0x1d2048: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the sum kept
 * alive past the inline vu0_sqrt by an empty asm use, so GCC cannot tie the root to the sum's $f4 (the root lands
 * in $f1 then $f0); the decodes' w, x, y, z, sum, y*y and trans conversion registers pinned).
 * Decodes two compressed keys to float keys (quaternions normalised), adds them with RenderWare's key add and
 * packs the result back. */
#include "animkey.h"
#include "maths.h"
#include "system.h"

static inline void decode_a(StdKeyFrame *k, CompressedKey *c)
{
    register float w __asm__("$f0");     /* nudge: the original keeps this key's w here */
    register float x __asm__("$f8");    /* nudge: the original keeps x in $f8 */
    register float y __asm__("$f7");    /* nudge: the original keeps y in $f7 */
    register float z __asm__("$f6");    /* nudge: the original keeps z in $f6 */
    float qs;
    float ts;
    float one;
    register float inv __asm__("$f4");   /* nudge: the original keeps the reciprocal in $f4 */
    register float d __asm__("$f4");     /* nudge: the original sums the squares in $f4 */
    int i0;
    register int i1 __asm__("$5");   /* nudge: trans[1] here */
    register int i2 __asm__("$2");   /* nudge: trans[2] here */
    register float p2 __asm__("$f3");   /* nudge: the original keeps y*y in $f3 */
    float root;

    qs = 1.0f / 16384.0f;
    w = (float)c->quat[3] * qs;
    x = (float)c->quat[0] * qs;
    y = (float)c->quat[1] * qs;
    z = (float)c->quat[2] * qs;
    ts = 1.0f / 1024.0f;
    k->trans[0] = (float)(i0 = c->trans[0]) * ts;
    k->trans[1] = (float)(i1 = c->trans[1]) * ts;
    k->trans[2] = (float)(i2 = c->trans[2]) * ts;
    p2 = y * y;
    d = x * x + p2 + z * z + w * w;
    root = vu0_sqrt(d);
    __asm__ __volatile__("" : : "f"(d));   /* nudge: keeps the sum alive in $f4 so the root cannot share it */
    one = 1.0f;
    inv = one / root;
    x = x * inv;
    y = y * inv;
    z = z * inv;
    w = w * inv;
    k->quat[0] = x;
    k->quat[1] = y;
    k->quat[2] = z;
    k->quat[3] = w;
    dpcmp(fptodp(c->time), 0.5);
    k->time = c->time;
}

static inline void decode_b(StdKeyFrame *k, CompressedKey *c)
{
    register float w __asm__("$f1");     /* nudge: the original keeps this key's w here */
    float x;
    float y;
    float z;
    float qs;
    float ts;
    float one;
    register float inv __asm__("$f4");   /* nudge: the original keeps the reciprocal in $f4 */
    register float d __asm__("$f4");     /* nudge: the original sums the squares in $f4 */
    register int i0 __asm__("$5");   /* nudge: the original converts trans[0] here */
    register int i1 __asm__("$4");   /* nudge: trans[1] here */
    register int i2 __asm__("$2");   /* nudge: trans[2] here */
    register float p2 __asm__("$f5");   /* nudge: the original keeps y*y, z*z and w*w in $f5, one at a time */
    register float p3 __asm__("$f5");
    register float p4 __asm__("$f5");
    register float c1 __asm__("$f3");   /* nudge: the original converts trans[1] into $f3 */
    float root;

    qs = 1.0f / 16384.0f;
    w = (float)c->quat[3] * qs;
    x = (float)c->quat[0] * qs;
    y = (float)c->quat[1] * qs;
    z = (float)c->quat[2] * qs;
    ts = 1.0f / 1024.0f;
    k->trans[0] = (float)(i0 = c->trans[0]) * ts;
    k->trans[1] = (c1 = (float)(i1 = c->trans[1]) * ts);
    k->trans[2] = (float)(i2 = c->trans[2]) * ts;
    p2 = y * y;
    d = x * x + p2;
    p3 = z * z;
    d = d + p3;
    p4 = w * w;
    d = d + p4;
    root = vu0_sqrt(d);
    __asm__ __volatile__("" : : "f"(d));   /* nudge: keeps the sum alive in $f4 so the root cannot share it */
    one = 1.0f;
    inv = one / root;
    x = x * inv;
    y = y * inv;
    z = z * inv;
    w = w * inv;
    k->quat[0] = x;
    k->quat[1] = y;
    k->quat[2] = z;
    k->quat[3] = w;
    dpcmp(fptodp(c->time), 0.5);
    k->time = c->time;
}

void anim_compressed_key_add(CompressedKey *out, CompressedKey *a, CompressedKey *b)
{
    StdKeyFrame ka, kb, kr;

    decode_a(&ka, a);
    decode_b(&kb, b);
    RpHAnimStdKeyFrameAdd(&kr, &ka, &kb);
    out->time = kr.time;
    out->quat[0] = (short)(int)(kr.quat[0] * 16384.0f);
    out->quat[1] = (short)(int)(kr.quat[1] * 16384.0f);
    out->quat[2] = (short)(int)(kr.quat[2] * 16384.0f);
    out->quat[3] = (short)(int)(kr.quat[3] * 16384.0f);
    out->trans[0] = (short)(int)(kr.trans[0] * 1024.0f);
    out->trans[1] = (short)(int)(kr.trans[1] * 1024.0f);
    out->trans[2] = (short)(int)(kr.trans[2] * 1024.0f);
}

/* anim_compressed_key_blend 0x1d2388 (no export entry: the export folds it into anim_compressed_key_add's range,
 * so it is written here, right after it, and compared as part of it). The compressed-key scheme's blend callback
 * (anim_register_compressed_key_scheme): anim_compressed_key_interpolate's VU0 blend with the weight t given
 * directly (no divide by the keys' time span): the shorter-arc blend of the two rotations, normalised, and the
 * blend of the translations, packed back into out's rotation and translation; out's time is left as it is
 * (verified from the words). Its first 50 words are the same as anim_compressed_key_interpolate's, so its loads and
 * stores are written the same way, with the same nudges. */
void anim_compressed_key_blend(CompressedKey *out, CompressedKey *a, CompressedKey *b, float t)
{
    register CompressedKey *o __asm__("$9");   /* nudge: the original keeps out in t1, freeing a0 */
    int v[24] __attribute__((aligned(16)));
    int flag;
    register int q0 __asm__("$3");   /* nudge: the original unpacks quat[0] into v1 */
    register int q1 __asm__("$4");   /* nudge: quat[1] into a0 */
    int q2, q3, q4;
    register int q5 __asm__("$8");   /* nudge: trans[1] into t0 */
    register int q6 __asm__("$2");   /* nudge: and trans[2] into v0 */
    float ta, tb;
    float f16, f20, f21;
    register float f17 __asm__("$f0");   /* nudge: the original keeps 1/1024 in $f0 */

    /* the a and b key fields, each read a few instructions before it is stored (the original's registers) */
    int qa0;
    register int qa1 __asm__("$7");   /* nudge: and quat[1] of a in a3 */
    register int qa2 __asm__("$2");   /* nudge: quat[2] and trans[1] of a in v0 */
    register int qa3 __asm__("$4");   /* nudge: trans[0] of a in a0 */
    register int qb0 __asm__("$2");   /* nudge: quat[0], quat[3] and trans[2] of b in v0 */
    int qb1;
    int qb2;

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
        "vnop\n\t"
        "vnop\n\t"
        "vaddw.xyzw $vf31, $vf0, $vf0\n\t"
        "vmul.xyzw $vf7, $vf1, $vf3\n\t"
        "vitof0.xyz $vf2, $vf2\n\t"
        "vitof0.xyz $vf4, $vf4\n\t"
        "vnop\n\t"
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
        "vmaddaw.xyzw ACC, $vf3, $vf10\n\t"
        "vmsubw.xyzw $vf5, $vf1, $vf10\n\t"
        "vsub.xyzw $vf9, $vf4, $vf2\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vmul.xyzw $vf7, $vf5, $vf5\n\t"
        "vadda.xyzw ACC, $vf2, $vf0\n\t"
        "vmaddw.xyzw $vf6, $vf9, $vf10\n\t"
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
    o->quat[0] = q0;
    o->trans[2] = q6;
    o->quat[1] = q1;
    o->quat[2] = q2;
    o->quat[3] = q3;
    o->trans[0] = q4;
    __asm__ __volatile__("" ::: "memory");   /* nudge: holds the original's instruction order */
    o->trans[1] = q5;
}
