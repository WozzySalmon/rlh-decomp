/* anim_compressed_key_add 0x1d2048: UNCHECKED (match_check.py: NO MATCH, 175 words differ, ours 331 words,
 * original 332; without the float pins the key's w and x take other registers, and GCC saves $f20 and $f21 in
 * another order around the argument copy; 2026-11-20: was a forced match, its 29 register pins and 18 empty asms
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: the sum kept alive past the inline
 * vu0_sqrt by an empty asm use, so GCC cannot tie the root to the sum's $f4 (the root lands in $f1 then $f0); the
 * decodes' w, x, y, z, sum, y*y and trans conversion registers pinned.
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
    float inv;
    float d;
    int i0;
    int i1;
    int i2;
    float p2;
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
    float w;
    float x;
    float y;
    float z;
    float qs;
    float ts;
    float one;
    float inv;
    float d;
    int i0;
    int i1;
    int i2;
    float p2;
    float p3;
    float p4;
    float c1;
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
    CompressedKey *o;
    int v[24] __attribute__((aligned(16)));
    int flag;
    int q0;
    int q1;
    int q2, q3, q4;
    int q5;
    int q6;
    float ta, tb;
    float f16, f20, f21;
    float f17;

    /* the a and b key fields, each read a few instructions before it is stored (the original's registers) */
    int qa0;
    int qa1;
    int qa2;
    int qa3;
    int qb0;
    int qb1;
    int qb2;

    qa0 = a->quat[0];
    qa1 = a->quat[1];
    o = out;
    v[0] = qa0;
    f16 = 1.0f / 16384.0f;
    qa2 = a->quat[2];
    v[1] = qa1;
    qa0 = a->quat[3];
    v[2] = qa2;
    qa3 = a->trans[0];
    v[3] = qa0;
    qa2 = a->trans[1];
    v[4] = qa3;
    qa0 = a->trans[2];
    v[5] = qa2;
    ta = a->time;
    v[6] = qa0;
    qb0 = b->quat[0];
    *(float *)&v[7] = ta;
    f17 = 1.0f / 1024.0f;
    qb1 = b->quat[1];
    v[8] = qb0;
    qb2 = b->quat[2];
    v[9] = qb1;
    qb0 = b->quat[3];
    v[10] = qb2;
    qb1 = b->trans[0];
    v[11] = qb0;
    qb2 = b->trans[1];
    v[12] = qb1;
    qb0 = b->trans[2];
    v[13] = qb2;
    tb = b->time;
    v[14] = qb0;
    *(float *)&v[15] = tb;
    *(float *)&v[16] = f16;
    *(float *)&v[17] = f17;
    v[18] = 0;
    f20 = 16384.0f;
    *(float *)&v[19] = t;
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
    o->quat[0] = q0;
    o->trans[2] = q6;
    o->quat[1] = q1;
    o->quat[2] = q2;
    o->quat[3] = q3;
    o->trans[0] = q4;
    o->trans[1] = q5;
}
