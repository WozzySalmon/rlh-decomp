/* anim_compressed_key_add 0x1d2048: decodes two compressed keys to float keys (quaternions normalised), adds them with RenderWare's key add and packs the result back. */
#include "animkey.h"
#include "maths.h"
#include "system.h"

static void decode(StdKeyFrame *k, CompressedKey *c)
{
    float x = (float)c->quat[0] * (1.0f / 16384.0f);
    float y = (float)c->quat[1] * (1.0f / 16384.0f);
    float z = (float)c->quat[2] * (1.0f / 16384.0f);
    float w = (float)c->quat[3] * (1.0f / 16384.0f);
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

void anim_compressed_key_add(CompressedKey *out, CompressedKey *a, CompressedKey *b)
{
    StdKeyFrame ka, kb, kr;

    decode(&ka, a);
    decode(&kb, b);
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
