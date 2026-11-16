/* anim_compressed_key_mul_recip 0x1d2770: UNCHECKED (match_check.py: NO MATCH, 78 words differ, ours 241 words,
 * original 246; the export's range also holds a second routine at +0x3c8, anim_compressed_key_stream_size, 4
 * words, which no single function here can cover; in the function itself the original keeps 1/16384 in $f20,
 * 1/1024 in $f21 and 1.0 in $f22 and ours orders them differently, so most float registers differ).
 * The compressed-key scheme's multiply-by-reciprocal callback: decodes two keys to float keys (quaternions
 * normalised, as anim_compressed_key_add does, here with the decode inlined), calls RenderWare's
 * RpHAnimStdKeyFrameMulRecip on them and packs both back (verified from the words). The export's range also holds
 * a second routine at 0x1d2b38 (anim_compressed_key_stream_size, unnamed: returns the animation's key count times
 * 22): not written here. */
#include "animkey.h"
#include "maths.h"
#include "system.h"

static inline void decode(StdKeyFrame *k, CompressedKey *c)
{
    float w = (float)c->quat[3] * (1.0f / 16384.0f);
    float x = (float)c->quat[0] * (1.0f / 16384.0f);
    float y = (float)c->quat[1] * (1.0f / 16384.0f);
    float z = (float)c->quat[2] * (1.0f / 16384.0f);
    float inv;

    k->trans[0] = (float)c->trans[0] * (1.0f / 1024.0f);
    k->trans[1] = (float)c->trans[1] * (1.0f / 1024.0f);
    k->trans[2] = (float)c->trans[2] * (1.0f / 1024.0f);
    inv = 1.0f / vu0_sqrt(x * x + y * y + z * z + w * w);
    k->quat[3] = w * inv;
    k->quat[0] = x * inv;
    k->quat[1] = y * inv;
    k->quat[2] = z * inv;
    dpcmp(fptodp(c->time), 0.5);       /* result unused (verified) */
    k->time = c->time;
}

void anim_compressed_key_mul_recip(CompressedKey *a, CompressedKey *b)
{
    StdKeyFrame ka, kb;

    decode(&ka, a);
    decode(&kb, b);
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
