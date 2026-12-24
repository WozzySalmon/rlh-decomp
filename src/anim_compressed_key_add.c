/* anim_compressed_key_add 0x1d2048: byte for byte the original's (match_check.py: MATCH, 2026-12-24, forced: since
 * the blend's block on the stack is volatile, probably the original's own, as in anim_compressed_key_interpolate).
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
 * (verified from the words). The block is `volatile` as there (the match is forced by the count's rule). */
void anim_compressed_key_blend(CompressedKey *out, CompressedKey *a, CompressedKey *b, float t)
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
        : "=r"(flag) : "r"(&v) : "memory");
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
        : : "r"(&v) : "memory");

    out->quat[0] = v.a.quat[0];
    out->quat[1] = v.a.quat[1];
    out->quat[2] = v.a.quat[2];
    out->quat[3] = v.a.quat[3];
    out->trans[0] = v.a.trans[0];
    out->trans[1] = v.a.trans[1];
    out->trans[2] = v.a.trans[2];
}
