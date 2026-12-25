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
    unsigned short word_08;             /* +0x80 as SoundVoiceFlags.word_08 (verified: sound_descriptor_volume) */
    unsigned short word_0a;             /* +0x82 as SoundVoiceFlags.word_0a (verified: sound_descriptor_volume) */
    short sound;                        /* +0x84 the sound's id (verified: sound_descriptor_volume) */
    signed char group;                   /* +0x86 the sound group (verified: sound_descriptor_volume) */
    /* bits 56 to 63, then +0x88's bits 0 to 9: SoundVoiceFlags' (sound.h) */
    unsigned long starts_out_of_range : 1, positional : 1, bit_58 : 1, streamed : 1, falloff : 2, own_range : 1, waits_out_of_range : 1;
    unsigned long panned : 1, stereo : 1, reused : 1, spread : 1, doppler : 1, effects : 1, waits_for_voice : 1, occludes : 1, directional : 1, occluded : 1;
} VoiceBits;

void soft_voice_init(SoundVoice *v)
{
    VoiceBits *b = (VoiceBits *)v;

    b->group = -1;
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
    b->word_08 = 0;
    b->word_0a = 0;
    b->positional = 0;
    b->starts_out_of_range = 0;
    b->bit_58 = 0;
    b->streamed = 0;
    b->own_range = 0;
    b->falloff = 0;
    b->waits_out_of_range = 0;
    b->panned = 0;
    b->stereo = 0;
    b->reused = 0;
    b->doppler = 0;
    b->effects = 0;
    b->waits_for_voice = 0;
    b->occluded = 0;
    b->occludes = 0;
    v->ramp_value = 1.0f;
    v->occlusion_gain = 1.0f;
    v->voice = -1;
    v->voice2 = -1;
    b->sound = -1;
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
