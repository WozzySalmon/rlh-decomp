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
    v->second_pan_left = 0;
    v->pan_target[2] = 0;
    v->second_pan_right = 0;
    v->pan_target[3] = 0;
    v->pan_left = 0;
    v->pan_target[0] = 0;
    v->pan_right = 0;
    v->pan_target[1] = 0;
    U16(v, 0x0e) = 0;
    U16(v, 0x0c) = 0;
    U16(v, 0x08) = 0;
    U16(v, 0x0a) = 0;
    v->flags = 0;
    v->ramp_left = 0;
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
    v->ramp_value = 1.0f;
    v->occlusion_gain = 1.0f;
    v->voice = -1;
    v->voice2 = -1;
    b->s84 = -1;
    v->stream = -1;
    v->ramp_total = 0;
    v->state = 0;
    v->saved_state = 0;
    *(unsigned int *)&v->doppler_distance = 0;   /* the word cleared: the original stores an integer zero */
    *(unsigned int *)&v->doppler_prev = 0;
    v->user = 0;
    v->active = 0;
    *(unsigned int *)&v->volume = 0;   /* the word cleared, as above */
    U8(v, 0x8a) = 0;
    v->pan = 0;
    *(unsigned int *)&v->pan_spread = 0;
    v->key = 0;
    *(unsigned int *)&v->attenuation = 0;
    v->serial = 0;
    v->update_count = 0;
    v->pitch_base = 0;
    *(unsigned int *)&v->ramp_to = 0;
    *(unsigned int *)&v->ramp_from = 0;
    *(unsigned int *)&v->occlusion_to = 0;
    *(unsigned int *)&v->occlusion_from = 0;
    v->occlusion_total = 0;
    v->occlusion_left = 0;
    v->surround_angle = -1.0f;
    v->surround_side = 0;
}
