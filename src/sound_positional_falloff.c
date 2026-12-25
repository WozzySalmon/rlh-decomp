/* sound_positional_falloff 0x15ce90: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the near
 * distance and the spread are one variable, the roots are the compiler's own sqrtf, a pan target is one conditional
 * expression, and the third row is read before the other two are copied).
 * Works out how loud a voice is on the left and the right (pan_target) from its
 * volume, its distance from the listener and, with output_mode 1 (the surround table) or 2 (by the cosine to the
 * listener's side), the way it lies (verified). A voice with no place in the world is panned by its own pan and
 * spread instead, or, when that is off, gets one loudness for all, which its pan now takes too.
 * Counted as forced for its one volatile vector (across), but that is probably the original's own (inferred: it loads
 * the cosine again at every use, as maths.h's vector helpers do with theirs). Marked so, 2026-12-24. */
#include "sound.h"
#include "system.h"
#include "renderware.h"
#include "player.h"      /* atan2f */

/* four floats, moved as two doublewords */
typedef struct SoundVec { float x, y, z, w; } __attribute__((aligned(8))) SoundVec;

/* the voice's flags: the original reads the two words at +0x80 as one of 64 bits (verified: ld) */
#define FLAGS64(voice) (*(unsigned long *)&(voice)->bits_80)
/* how the sound falls off: 1 a straight line, 0 by powers of two, else the same turned round */
#define FALLOFF(voice) ((unsigned int)(FLAGS64(voice) >> 60) & 3)
/* the range is the voice's own */
#define OWN_RANGE(voice) ((unsigned int)(FLAGS64(voice) >> 62) & 1)

#define MIN(a, b) ((a) < (b) ? (a) : (b))

static __inline__ SoundVec sound_vec(float x, float y, float z, float w)
{
    SoundVec v = { x, y, z, w };

    return v;
}

#define CLAMP01(v) ((v) < 0.0f ? 0.0f : (v) > 1.0f ? 1.0f : (v))

/* the way from b to a as a unit vector, and its length, in every word of *length, on VU0 */
static __inline__ void sound_direction(SoundVec *way, SoundVec *length, SoundVec *a, SoundVec *b)
{
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%3)\n\t"
        "lqc2 $vf2, 0(%2)\n\t"
        "vsub.xyzw $vf3, $vf1, $vf2\n\t"
        "vmul.xyzw $vf5, $vf3, $vf3\n\t"
        "vaddy.x $vf5, $vf5, $vf5\n\t"
        "vaddz.x $vf5, $vf5, $vf5\n\t"
        "vsqrt Q, $vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.w $vf4, $vf0, Q\n\t"
        "vdiv Q, $vf0w, $vf4w\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw $vf3, $vf3, Q\n\t"
        "sqc2 $vf3, 0(%0)\n\t"
        "sqc2 $vf4, 0(%1)"
        : : "r"(way), "r"(length), "r"(a), "r"(b) : "memory");
}

#define FLAGS64_88(voice) (*(unsigned long *)&(voice)->bits_88)
/* the voice has a place in the world */
#define POSITIONAL(voice) ((unsigned int)(FLAGS64(voice) >> 57) & 1)

/* it is panned by the way it lies */
#define DIRECTIONAL(voice) ((unsigned int)(FLAGS64_88(voice) >> 8) & 1)
/* it has a second pair of pans, pan_spread away */
#define HAS_SPREAD(voice) ((unsigned int)(FLAGS64_88(voice) >> 3) & 1)

#define LISTENER_ROW(row) (*(SoundVec *)&sound_listener.row)

/* a pan target: v as a whole number, held between 0 and the limit */
#define SET_PAN(pan, v, limit) \
    (pan) = (short)(int)(v) < 0 ? 0 : (short)(int)(v) > (short)(int)(limit) ? (int)(limit) : (int)(v)

/* the voice's position (+0x50): the original copies it as something that lies on 8 bytes (verified: ld), which the
 * 64-bit flags word in the voice would make it (inferred) */
#define VOICE_POSITION(voice) (*(SoundVec *)((long *)(voice) + 10))

/* three floats, moved as a doubleword and a word: both lie on 8 bytes */
#define COPY3(o, v) memcpy((SoundVec *)&(o), (SoundVec *)&(v), sizeof(RwV3d))

/* *a . *b (x, y, z), left in every word of *a, on VU0 */
static __inline__ void sound_dot(SoundVec *a, SoundVec *b)
{
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%0)\n\t"
        "lqc2 $vf2, 0(%1)\n\t"
        "vmul.xyz $vf3, $vf1, $vf2\n\t"
        "vaddy.x $vf3, $vf3, $vf3\n\t"
        "vaddz.x $vf3, $vf3, $vf3\n\t"
        "sqc2 $vf3, 0(%0)"
        : : "r"(a), "r"(b) : "memory");
}

void sound_positional_falloff(SoundVoice *voice)
{
    float full;
    float scaled;
    float amount;       /* the distance full volume lasts to; for a voice with no place, its spread */

    if (voice) {
        SoundSystem *system = &sound_system;

        amount = 0.0f;
        full = sound_system.volume_limit * voice->volume * voice->ramp_value * voice->occlusion_gain;
        switch (POSITIONAL(voice)) {
        case 1: {
            SoundVec listener = sound_vec(sound_listener.eye.x, sound_listener.eye.y, sound_listener.eye.z, 0.0f);
            SoundVec position = sound_vec(voice->position.x, voice->position.y, voice->position.z, 0.0f);
            SoundVec way;
            SoundVec length;
            float range;
            float left;
            float right;

            memset(&way, 0, sizeof(way));
            memset(&length, 0, sizeof(length));
            sound_direction(&way, &length, &listener, &position);
            voice->doppler_prev = voice->doppler_distance;
            voice->doppler_distance = length.w;
            if (OWN_RANGE(voice))
                range = (float)(unsigned char)(voice->bits_88 >> 24);
            else
                range = (float)sound_system.default_range;
            if (FALLOFF(voice) != 1)
                amount = range / 10.0f;
            else
                amount = range * 0.2f;
            if (FALLOFF(voice) == 1) {
                if (voice->doppler_distance >= range) {
                    voice->attenuation = 0.0f;
                } else if (voice->doppler_distance < amount) {
                    voice->attenuation = 1.0f;
                } else {
                    float slope = -1.0f / (range * 0.8f);

                    voice->attenuation = slope * voice->doppler_distance + -slope * range;
                    voice->attenuation = CLAMP01(voice->attenuation);
                }
            } else if (FALLOFF(voice) == 0) {
                if (voice->doppler_distance >= range) {
                    voice->attenuation = 0.0f;
                } else if (voice->doppler_distance < amount) {
                    voice->attenuation = 1.0f;
                } else {
                    voice->attenuation = MIN(1.0f, 1.0f / powf(2.0f, voice->doppler_distance / amount - 1.0f));
                    voice->attenuation = CLAMP01(voice->attenuation);
                }
            } else {
                if (voice->doppler_distance >= range) {
                    voice->attenuation = 0.0f;
                } else {
                    voice->attenuation = 1.0f - 1.0f / powf(2.0f, (range - voice->doppler_distance) / amount);
                    voice->attenuation = CLAMP01(voice->attenuation);
                }
            }
            scaled = full * voice->attenuation;
            if (DIRECTIONAL(voice) && (sound_system.output_mode == 1 || sound_system.output_mode == 2)) {
                if (sound_system.output_mode == 1) {
                    RwMatrix inverse;
                    RwMatrix m;
                    SoundVec place;
                    float angle;
                    float turn;
                    SoundVec eye, ahead, up, side;
                    float x = -sound_listener.row0.x;
                    float y = -sound_listener.row0.y;
                    float z = -sound_listener.row0.z;
                    float w = -*(float *)&sound_listener.row0_w;

                    ahead = LISTENER_ROW(row2_negated);
                    up = LISTENER_ROW(row1);
                    side.x = x;
                    side.y = y;
                    side.z = z;
                    side.w = w;
                    eye = LISTENER_ROW(eye);
                    COPY3(place, VOICE_POSITION(voice));
                    COPY3(m.right, ahead);
                    COPY3(m.up, up);
                    COPY3(m.at, side);
                    COPY3(m.pos, eye);
                    RwMatrixUpdate(&m);
                    RwMatrixInvert(&inverse, &m);
                    RwV3dTransformPoints((RwV3d *)&place, (RwV3d *)&place, 1, &inverse);
                    turn = atan2f(place.z, place.x);
                    if (turn > 0.0f)
                        angle = 57.295776f * (6.2831855f - turn);
                    else
                        angle = -turn * 57.295776f;
                    /* the side changes only when the angle passes straight ahead */
                    if (voice->surround_angle != -1.0f) {
                        if (voice->surround_side != 0) {
                            if ((voice->surround_angle >= 270.0f && angle <= 90.0f)
                                || (voice->surround_angle <= 90.0f && angle >= 270.0f))
                                voice->surround_side = 0;
                        } else {
                            if (voice->surround_angle >= 270.0f && angle <= 90.0f)
                                voice->surround_side = 2;
                            else if (voice->surround_angle <= 90.0f && angle >= 270.0f)
                                voice->surround_side = 1;
                        }
                    }
                    sound_surround_pan(voice->surround_side, angle, &left, &right);
                    voice->surround_angle = angle;
                } else {
                    volatile SoundVec across = sound_vec(sound_listener.row0.x, sound_listener.row0.y, sound_listener.row0.z, 0.5f);
                    SoundVec ahead = sound_vec(sound_listener.row2_negated.x, sound_listener.row2_negated.y,
                        sound_listener.row2_negated.z, 1.0f);      /* never used */

                    sound_dot((SoundVec *)&across, &way);
                    right = sqrtf((across.x + 1.0f) * 0.5f);
                    left = sqrtf((1.0f - across.x) * 0.5f);
                }
                voice->pan_target[0] = (int)(scaled * left);
                voice->pan_target[1] = (int)(scaled * right);
            } else {
                SET_PAN(voice->pan_target[0], scaled * 0.70711f, full);
                SET_PAN(voice->pan_target[1], scaled * 0.70711f, full);
            }
            break;
        }
        default:
            voice->attenuation = 1.0f;
            if ((sound_system.output_mode == 1 || sound_system.output_mode == 2) && (voice->bits_88 & 1)) {
                float left = 0.5f - voice->pan;
                float right;

                if (left < 0.0f)
                    left = -left;
                right = voice->pan + 0.5f;
                if (right < 0.0f)
                    right = -right;
                if (HAS_SPREAD(voice)) {
                    float second;

                    amount = voice->pan_spread;
                    second = full * (amount + 0.5f);
                    SET_PAN(voice->pan_target[2], second, full);
                    SET_PAN(voice->pan_target[3], second, full);
                    if (amount > 0.0f) {
                        float apart = left - right;
                        float scale;

                        if (apart < 0.0)
                            apart = -apart;
                        scale = (1.0f - (amount + amount) * (amount + amount)) * apart;
                        left *= scale;
                        right *= scale;
                    }
                }
                SET_PAN(voice->pan_target[0], full * left, full);
                SET_PAN(voice->pan_target[1], full * right, full);
            } else {
                SET_PAN(voice->pan_target[1], full * 0.70711f, system->volume_limit);
                voice->pan_target[0] = voice->pan_right = voice->pan_target[1];
                voice->pan_left = voice->pan_target[1];
            }
            break;
        }
    }
}
