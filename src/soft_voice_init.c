/* soft_voice_init 0x15c4a0: resets a 0xb0-byte soft voice record to its defaults (zeros, 1.0 floats, 0xff ids, -1 stream, -1.0 at +0xa4). */
#include "sound.h"

/* Fields of the record not yet named in SoundVoice (offsets verified from the stores). */
#define U8(v, off)  (*(unsigned char *)((char *)(v) + (off)))
#define U16(v, off) (*(unsigned short *)((char *)(v) + (off)))
#define U32(v, off) (*(unsigned int *)((char *)(v) + (off)))
#define F32(v, off) (*(float *)((char *)(v) + (off)))

void soft_voice_init(SoundVoice *v)
{
    U8(v, 0x86) = 0xff;
    U16(v, 0x14) = 0;
    U16(v, 0x04) = 0;
    U16(v, 0x16) = 0;
    U16(v, 0x06) = 0;
    U16(v, 0x10) = 0;
    U16(v, 0x00) = 0;
    U16(v, 0x12) = 0;
    U16(v, 0x02) = 0;
    U16(v, 0x0e) = 0;
    U16(v, 0x0c) = 0;
    U16(v, 0x08) = 0;
    U16(v, 0x0a) = 0;
    v->flags = 0;
    memset(&v->position, 0, 16);
    U16(v, 0x3a) = 0;
    U16(v, 0x80) = 0;
    U16(v, 0x82) = 0;
    v->bits_84 &= 0x00ffffff;
    v->bits_88 &= 0xfffffd08;
    F32(v, 0x28) = 1.0f;
    F32(v, 0x1c) = 1.0f;
    v->voice2 = -1;
    U16(v, 0x84) = 0xffff;
    v->stream = -1;
    v->voice = -1;
    U16(v, 0x38) = 0;
    v->state = 0;
    U32(v, 0x68) = 0;
    U32(v, 0x44) = 0;
    U32(v, 0x40) = 0;
    v->user = 0;
    v->active = 0;
    U32(v, 0x18) = 0;
    U8(v, 0x8a) = 0;
    v->pan = 0;
    U32(v, 0x90) = 0;
    U32(v, 0x94) = 0;
    U32(v, 0x7c) = 0;
    v->serial = 0;
    U32(v, 0x9c) = 0;
    U16(v, 0x3e) = 0;
    U32(v, 0x20) = 0;
    U32(v, 0x24) = 0;
    U32(v, 0x2c) = 0;
    U32(v, 0x30) = 0;
    U16(v, 0x34) = 0;
    U16(v, 0x36) = 0;
    F32(v, 0xa4) = -1.0f;
    U32(v, 0xa0) = 0;
}
