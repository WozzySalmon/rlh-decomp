/* anim_compressed_key_mul_recip 0x1d2770: UNCHECKED (match_check.py: NO MATCH, 60 words differ, ours 246 words,
 * original 246; the two keys' floats and the converted integers sit in other registers (the original's x, y, z in
 * f8, f7, f6, the reciprocal and the sum in f4, the squares in f3 or f5); 2026-11-20: was a forced match, its 21
 * register pins and three empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the
 * decode's empty asm also takes z, which delays it one slot, so the 1/1024 constant's li.s takes its original
 * slot.
 * The compressed-key scheme's multiply-by-reciprocal callback: decodes two keys to float keys (quaternions
 * normalised, as anim_compressed_key_add does, here with the decode inlined), calls RenderWare's
 * RpHAnimStdKeyFrameMulRecip on them and packs both back (verified from the words). The export's range also holds
 * a second routine at 0x1d2b38 (anim_compressed_key_stream_size: the animation's key count times 22), written at
 * the end of this file. */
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
    int iw;
    int i0;
    int i1;
    int i2;
    float p2;
    float root;
    qs = 1.0f / 16384.0f;
    w = (float)(iw = c->quat[3]) * qs;
    x = (float)c->quat[0] * qs;
    y = (float)c->quat[1] * qs;
    z = (float)c->quat[2] * qs;
    ts = 1.0f / 1024.0f;
    k->trans[0] = (float)(i0 = c->trans[0]) * ts;
    k->trans[1] = (float)(i1 = c->trans[1]) * ts;
    /* nudge: a use of z here makes this (instruction-less) asm wait a slot, so the 1/1024 constant's
       li.s takes the slot the original gives it instead of the next one */
    i2 = (int)c->trans[2];
    k->trans[2] = (float)i2 * ts;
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
