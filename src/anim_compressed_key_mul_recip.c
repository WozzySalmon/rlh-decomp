/* anim_compressed_key_mul_recip 0x1d2770: byte for byte the original's (match_check.py: MATCH, 2026-11-20, both
 * decodes scale x, y, z, w, sum four squares in one expression and reuse the sum as the reciprocal).
 * The compressed-key scheme's multiply-by-reciprocal callback: decodes two keys to float keys (quaternions
 * normalised, as anim_compressed_key_add does, here with the decode inlined), calls RenderWare's
 * RpHAnimStdKeyFrameMulRecip on them and packs both back (verified from the words). The export's range also holds
 * a second routine at 0x1d2b38 (anim_compressed_key_stream_size: the animation's key count times 22), written at
 * the end of this file.
 *
 * Plain C shapes the registers: both decodes scale the quaternion x, y, z, w in that order, accumulate the four
 * squares in one expression, and reuse the square sum as the reciprocal. That puts the three shared constants in
 * $f20/$f21/$f22 and the sum and reciprocal in $f4, as the original has them, without a register pin. */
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
    int iw;
    int i0;
    int i1;
    int i2;
    float root;
    qs = 1.0f / 16384.0f;
    x = (float)c->quat[0] * qs;
    y = (float)c->quat[1] * qs;
    z = (float)c->quat[2] * qs;
    w = (float)(iw = c->quat[3]) * qs;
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
    int i0;
    int i1;
    int i2;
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

void anim_compressed_key_mul_recip(CompressedKey *a, CompressedKey *b)
{
    StdKeyFrame ka, kb;

    decode_a(&ka, a);
    decode_b(&kb, b);
    RpHAnimStdKeyFrameMulRecip(&ka, &kb);
    a->time = ka.time;
    a->quat[0] = (short)(int)(ka.quat[0] * 16384.0f);
    a->quat[1] = (short)(int)(ka.quat[1] * 16384.0f);
    a->quat[2] = (short)(int)(ka.quat[2] * 16384.0f);
    a->quat[3] = (short)(int)(ka.quat[3] * 16384.0f);
    a->trans[0] = (short)(int)(ka.trans[0] * 1024.0f);
    a->trans[1] = (short)(int)(ka.trans[1] * 1024.0f);
    a->trans[2] = (short)(int)(ka.trans[2] * 1024.0f);
    b->time = kb.time;
    b->quat[0] = (short)(int)(kb.quat[0] * 16384.0f);
    b->quat[1] = (short)(int)(kb.quat[1] * 16384.0f);
    b->quat[2] = (short)(int)(kb.quat[2] * 16384.0f);
    b->quat[3] = (short)(int)(kb.quat[3] * 16384.0f);
    b->trans[0] = (short)(int)(kb.trans[0] * 1024.0f);
    b->trans[1] = (short)(int)(kb.trans[1] * 1024.0f);
    b->trans[2] = (short)(int)(kb.trans[2] * 1024.0f);
}

/* anim_compressed_key_stream_size 0x1d2b38 (no export entry: in anim_compressed_key_mul_recip's range): the
 * scheme's stream-size callback: 22 bytes on the stream for each key (verified from the words). */
int anim_compressed_key_stream_size(CompressedKeyAnim *anim)
{
    return anim->count * 22;
}
