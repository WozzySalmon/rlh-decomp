/* anim_compressed_key_mul_recip 0x1d2770: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since
 * the decode's empty asm also takes z, which delays it one slot, so the 1/1024 constant's li.s takes its original
 * slot).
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
    register float w __asm__("$f0");     /* nudge: the original keeps this key's w here */
    register float x __asm__("$f8");    /* nudge: the original keeps x in $f8 */
    register float y __asm__("$f7");    /* nudge: the original keeps y in $f7 */
    register float z __asm__("$f6");    /* nudge: the original keeps z in $f6 */
    float qs;
    float ts;
    float one;
    register float inv __asm__("$f4");   /* nudge: the original keeps the reciprocal in $f4 */
    register float d __asm__("$f4");     /* nudge: the original sums the squares in $f4 */
    register int iw __asm__("$2");
    register int i0 __asm__("$5");
    register int i1 __asm__("$4");   /* nudge: trans[1] here */
    register int i2 __asm__("$3");
    register float p2 __asm__("$f3");   /* nudge: the original keeps y*y in $f3 */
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
    __asm__("" : "=r"(i2) : "0"((int)c->trans[2]), "f"(z));
    k->trans[2] = (float)i2 * ts;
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
