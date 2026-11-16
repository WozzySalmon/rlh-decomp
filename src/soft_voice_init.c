/* soft_voice_init 0x15c4a0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the flag words
 * at +0x80/+0x88 are 1-bit fields of two 64-bit units (cleared one by one, one ld/sd each), through a struct that
 * starts at the voice; the -1 stores in the original's order).
 * Resets a 0xb0-byte soft voice record to its defaults (zeros, 1.0 floats, 0xff ids, -1 stream, -1.0 at +0xa4). */
#include "sound.h"

/* Fields of the record not yet named in SoundVoice (offsets verified from the stores). */
#define U8(v, off)  (*(unsigned char *)((char *)(v) + (off)))
#define U16(v, off) (*(unsigned short *)((char *)(v) + (off)))
#define U32(v, off) (*(unsigned int *)((char *)(v) + (off)))
#define F32(v, off) (*(float *)((char *)(v) + (off)))

/* The voice's flag words at +0x80 and +0x88, read as 64-bit units with 1-bit fields (the original clears them one field at a time; verified: the instructions). */
typedef struct VoiceBits {
    char before[0x80];                  /* +0x00 the rest of the voice */
    unsigned short s80;                 /* +0x80 */
    unsigned short s82;                 /* +0x82 */
    short s84;                          /* +0x84 */
    signed char c86;                    /* +0x86 */
    unsigned long b56 : 1, b57 : 1, b58 : 1, b59 : 1, b60 : 2, b62 : 1, b63 : 1;
    unsigned long f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1, f8 : 1, f9 : 1;
} VoiceBits;

void soft_voice_init(SoundVoice *v)
{
    VoiceBits *b = (VoiceBits *)v;

    b->c86 = -1;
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
    U16(v, 0x3a) = 0;
    memset(&v->position, 0, 16);
    b->s80 = 0;
    b->s82 = 0;
    b->b57 = 0;
    b->b56 = 0;
    b->b58 = 0;
    b->b59 = 0;
    b->b62 = 0;
    b->b60 = 0;
    b->b63 = 0;
    b->f0 = 0;
    b->f1 = 0;
    b->f2 = 0;
    b->f4 = 0;
    b->f5 = 0;
    b->f6 = 0;
    b->f9 = 0;
    b->f7 = 0;
    F32(v, 0x1c) = 1.0f;
    F32(v, 0x28) = 1.0f;
    v->voice = -1;
    v->voice2 = -1;
    b->s84 = -1;
    v->stream = -1;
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
    U32(v, 0x7c) = 0;
    U32(v, 0x94) = 0;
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
