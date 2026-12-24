/* sound_out_of_range 0x15da18: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since its two points
 * are built by value in blocks of their own, the flags are cut out of the 64-bit word anew each time, and the
 * distance is loaded again at each use).
 * Works out how loud the voice is at the listener, 0..1, from its distance against its
 * audible range (its own, or the system's default) and the way it falls off, and returns 1 when that is 0 (too far to
 * hear) or for a null voice (verified). Full volume lasts to a tenth of the range (a fifth on the straight line).
 * Counted as forced for its volatile distance vector, but that is probably the original's own (inferred: it loads the
 * distance again at every use, as maths.h's vector helpers do with theirs). Marked so, 2026-12-24. */
#include "sound.h"
#include "system.h"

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

/* the way from b to a as a unit vector (dropped here) and its length, in every word of *length, on VU0 */
static __inline__ void sound_distance(SoundVec *length, SoundVec *a, SoundVec *b)
{
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%2)\n\t"
        "lqc2 $vf2, 0(%1)\n\t"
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
        "sqc2 $vf4, 0(%0)"
        : : "r"(length), "r"(a), "r"(b) : "memory");
}

int sound_out_of_range(SoundVoice *voice)
{
    float volume = 0.0f;

    if (voice) {
        SoundVec listener = sound_vec(sound_listener_position.x, sound_listener_position.y, sound_listener_position.z, 0.0f);
        {
            SoundVec position = sound_vec(voice->position.x, voice->position.y, voice->position.z, 0.0f);
            {
                volatile SoundVec length;
                float range;
                float near;

                memset((void *)&length, 0, sizeof(length));
                sound_distance((SoundVec *)&length, &listener, &position);
                if (OWN_RANGE(voice))
                    range = (float)(unsigned char)(voice->bits_88 >> 24);
                else
                    range = (float)sound_system.default_range;
                if (FALLOFF(voice) != 1)
                    near = range / 10.0f;
                else
                    near = range * 0.2f;
                if (FALLOFF(voice) == 1) {
                    if (length.w >= range) {
                        volume = 0.0f;
                    } else if (length.w < near) {
                        volume = 1.0f;
                    } else {
                        float slope = -1.0f / (range * 0.8f);

                        volume = slope * length.w + -slope * range;
                        volume = CLAMP01(volume);
                    }
                } else if (FALLOFF(voice) == 0) {
                    if (length.w < near) {
                        volume = 1.0f;
                    } else if (length.w > range) {
                        volume = 0.0f;
                    } else {
                        volume = MIN(1.0f, 1.0f / powf(2.0f, length.w / near - 1.0f));
                        volume = CLAMP01(volume);
                    }
                } else {
                    if (length.w > range) {
                        volume = 0.0f;
                    } else {
                        volume = 1.0f - 1.0f / powf(2.0f, (range - length.w) / near);
                        volume = CLAMP01(volume);
                    }
                }
            }
        }
    }
    return volume > 0.0f ? 0 : 1;
}
