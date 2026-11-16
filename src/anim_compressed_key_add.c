/* anim_compressed_key_add 0x1d2048: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the sum kept
 * alive past the inline vu0_sqrt by an empty asm use, so GCC cannot tie the root to the sum's $f4 (the root lands
 * in $f1 then $f0); the decodes' y*y and trans conversion registers pinned).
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
    register float qs __asm__("$f20");  /* nudge: the original keeps 1/16384 in $f20 */
    register float ts __asm__("$f21");  /* nudge: the original keeps 1/1024 in $f21 */
    register float one __asm__("$f22"); /* nudge: the original keeps 1.0 in $f22 */
    register float inv __asm__("$f4");   /* nudge: the original keeps the reciprocal in $f4 */
    register float d __asm__("$f4");     /* nudge: the original sums the squares in $f4 */
    register int i0 __asm__("$4");   /* nudge: the original converts trans[0] here */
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
    register float x __asm__("$f8");    /* nudge: the original keeps x in $f8 */
    register float y __asm__("$f7");    /* nudge: the original keeps y in $f7 */
    register float z __asm__("$f6");    /* nudge: the original keeps z in $f6 */
    register float qs __asm__("$f20");  /* nudge: the original keeps 1/16384 in $f20 */
    register float ts __asm__("$f21");  /* nudge: the original keeps 1/1024 in $f21 */
    register float one __asm__("$f22"); /* nudge: the original keeps 1.0 in $f22 */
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
