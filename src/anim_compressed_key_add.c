/* anim_compressed_key_add 0x1d2048: UNCHECKED (match_check.py: NO MATCH, 43 words differ, ours 332 words, original
 * 332; only the blend's buffer-fill schedule (+0x348..+0x3fc) differs; add, the VU0 body and the tail match).
 * Both decodes now use mul_recip's plain-C shape: scale x, y, z, w in that
 * order, sum the four squares in one expression and reuse the sum as the reciprocal. That puts the three shared
 * constants in $f20/$f21/$f22 and the sum and reciprocal in $f4, and makes the add's 208 words exact.
 * Decodes two compressed keys to float keys (quaternions normalised), adds them with RenderWare's key add and
 * packs the result back. */
#include "animkey.h"
#include "maths.h"
#include "system.h"

static inline void decode_a(StdKeyFrame *k, CompressedKey *c)
{
    float w;
    float x;
    float y;
    float z;
    float qs;
    float ts;
    float one;
    float d;
    int i0;
    int i1;
    int i2;
    float root;
    qs = 1.0f / 16384.0f;
    x = (float)c->quat[0] * qs;
    y = (float)c->quat[1] * qs;
    z = (float)c->quat[2] * qs;
    w = (float)c->quat[3] * qs;
    ts = 1.0f / 1024.0f;
    k->trans[0] = (float)(i0 = c->trans[0]) * ts;
    k->trans[1] = (float)(i1 = c->trans[1]) * ts;
    i2 = (int)c->trans[2];
    k->trans[2] = (float)i2 * ts;
    d = x * x + y * y + z * z + w * w;
    root = vu0_sqrt(d);
    one = 1.0f;
    d = one / root;
    x = x * d;
    y = y * d;
    z = z * d;
    w = w * d;
    k->quat[0] = x;
    k->quat[1] = y;
    k->quat[2] = z;
    k->quat[3] = w;
    dpcmp(fptodp(c->time), 0.5);
    k->time = c->time;
}

static inline void decode_b(StdKeyFrame *k, CompressedKey *c)
{
    float w;
    float x;
    float y;
    float z;
    float qs;
    float ts;
    float one;
    float d;
    float root;

    qs = 1.0f / 16384.0f;
    w = (float)c->quat[3] * qs;
    x = (float)c->quat[0] * qs;
    y = (float)c->quat[1] * qs;
    z = (float)c->quat[2] * qs;
    ts = 1.0f / 1024.0f;
    k->trans[0] = (float)c->trans[0] * ts;
    k->trans[1] = (float)c->trans[1] * ts;
    k->trans[2] = (float)c->trans[2] * ts;
    d = x * x + y * y + z * z + w * w;
    root = vu0_sqrt(d);
    one = 1.0f;
    d = one / root;
    x = x * d;
    y = y * d;
    z = z * d;
    w = w * d;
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
 * (verified from the words). Its first 50 words match anim_compressed_key_interpolate's shape, with a C branch
 * for the dot-sign negate and three reused temporaries to avoid a loop note before that branch. */
void anim_compressed_key_blend(CompressedKey *out, CompressedKey *a, CompressedKey *b, float t)
{
    int v[24] __attribute__((aligned(16)));
    int flag;
    int q0, q1, q2, q3, q4, q5, q6;
    /* nudge: three reused temporaries keep the 96-byte frame without a DEBUG_STUB() loop note
     * (which would 8-align the C branch label below and add a nop). */
    int r0, r1, r2;

    r0 = a->quat[0]; v[0] = r0;
    r1 = a->quat[1]; v[1] = r1;
    r2 = a->quat[2]; v[2] = r2;
    r0 = a->quat[3]; v[3] = r0;
    r1 = a->trans[0]; v[4] = r1;
    r2 = a->trans[1]; v[5] = r2;
    r0 = a->trans[2]; v[6] = r0;
    *(float *)&v[7] = a->time;
    r2 = b->quat[0]; v[8] = r2;
    r0 = b->quat[1]; v[9] = r0;
    r1 = b->quat[2]; v[10] = r1;
    r2 = b->quat[3]; v[11] = r2;
    r0 = b->trans[0]; v[12] = r0;
    r1 = b->trans[1]; v[13] = r1;
    r2 = b->trans[2]; v[14] = r2;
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
        ".set pop"
        : "=r"(flag) : "r"(v) : "memory");
    if (flag & 0x80)
        __asm__ __volatile__("vsub.xyzw $vf3, $vf30, $vf3");
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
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
        "sqc2 $vf6, 16(%0)\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vftoi0.xyzw $vf5, $vf5\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        ".set pop"
        : : "r"(v) : "memory");

    q0 = v[0];
    q1 = v[1];
    q2 = v[2];
    q3 = v[3];
    q4 = v[4];
    q5 = v[5];
    q6 = v[6];
    out->quat[0] = q0;
    out->quat[1] = q1;
    out->quat[2] = q2;
    out->quat[3] = q3;
    out->trans[0] = q4;
    out->trans[1] = q5;
    out->trans[2] = q6;
}
