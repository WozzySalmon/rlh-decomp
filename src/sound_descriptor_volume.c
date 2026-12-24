/* sound_descriptor_volume 0x15fca0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the
 * voice's flags are bit-fields of 64-bit words, one short holds the pitch's random amount and then the volume's, and
 * only the missing descriptor's release stands at the end).
 * Takes a soft voice for a sound descriptor and fills it in: the sound, its flags,
 * a random delay, the pitch, the volume and the pan, each with its random amount, and what the sample says of itself
 * (verified). A descriptor that wants it takes over a playing voice of the same key and sound instead. Returns the
 * handle (the serial in the high half, the voice's index in the low), -4 when sound is off, -1 when no voice is
 * free, -2 for no descriptor, no sound or no sample. */
#include "sound.h"
#include "system.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40fb18, unsigned short sound_voice_serial);
OWN(0x40fb28, SoundVoice *sound_voices);

#define ABS(v) ((v) < 0 ? -(v) : (v))
#define CLAMP01(v) ((v) < 0.0f ? 0.0f : (v) > 1.0f ? 1.0f : (v))

/* a pan of -64..64 as -0.5..0.5 */
static __inline__ float pan_value(signed char pan)
{
    return pan < -64 ? -0.5f : pan > 64 ? 0.5f : (float)pan * 0.0078125f;
}

int sound_descriptor_volume(void *descriptor, int user)
{
    SoundDescriptor *d = descriptor;
    SoundVoice *v = 0;
    SfxSample *sample;
    short random;       /* the pitch's random amount, then the volume's in tenths of a step */
    unsigned short rate;

    if (!(sound_system.flags & 1))
        return -4;
    if (d) {
        if (d->flags & 8) {
            SoundVoice *playing;

            for (playing = sound_voice_list; playing; playing = playing->next) {
                if (playing->key == d->key && VOICE_FLAGS(playing)->sound == (unsigned short)d->sound
                    && playing->state == 4) {
                    v = playing;
                    VOICE_FLAGS(v)->reused = 1;
                    break;
                }
            }
        }
        if (!v) {
            v = soft_voice_alloc();
            if (!v)
                return -1;
        }
        if ((VOICE_FLAGS(v)->sound = d->sound) == 0) {
            soft_voice_release(v);
            return -2;
        }
        VOICE_FLAGS(v)->word_08 = d->word_08;
        VOICE_FLAGS(v)->word_0a = d->word_0a;
        VOICE_FLAGS(v)->group = d->group;
        VOICE_FLAGS(v)->positional = DESCRIPTOR_FLAGS(d)->positional;
        VOICE_FLAGS(v)->directional = DESCRIPTOR_FLAGS(d)->positional;
        VOICE_FLAGS(v)->starts_out_of_range = *(unsigned short *)&d->flags;     /* its bit 0 */
        VOICE_FLAGS(v)->bit_58 = DESCRIPTOR_FLAGS(d)->bit_2;
        VOICE_FLAGS(v)->falloff = DESCRIPTOR_FLAGS(d)->falloff;
        VOICE_FLAGS(v)->own_range = DESCRIPTOR_FLAGS(d)->own_range;
        VOICE_FLAGS(v)->waits_out_of_range = DESCRIPTOR_FLAGS(d)->waits_out_of_range;
        VOICE_FLAGS(v)->panned = DESCRIPTOR_FLAGS(d)->panned;
        VOICE_FLAGS(v)->doppler = DESCRIPTOR_FLAGS(d)->doppler;
        VOICE_FLAGS(v)->effects = DESCRIPTOR_FLAGS(d)->effects;
        VOICE_FLAGS(v)->waits_for_voice = DESCRIPTOR_FLAGS(d)->waits_for_voice;
        VOICE_FLAGS(v)->occludes = DESCRIPTOR_FLAGS(d)->occludes;
        v->key = d->key;
        VOICE_FLAGS(v)->range = d->range;
        if (d->delay_random)
            VOICE_FLAGS(v)->delay = rand() % d->delay_random;
        else
            VOICE_FLAGS(v)->delay = 0;

        random = 0;
        if (d->pitch_random)
            random = rand() % (d->pitch_random * 2) - d->pitch_random;
        {
            int index = random + 360;

            rate = sound_pitch_table[d->pitch_index + index];
        }
        sample = sfx_sample_by_id(d->sound);
        if (!sample) {
            soft_voice_release(v);
            return -2;
        }
        v->pitch_base = v->pitch = sample->pitch_rate * rate / 48000;

        if (DESCRIPTOR_FLAGS(d)->volume_random) {
            unsigned short most = ABS(DESCRIPTOR_FLAGS(d)->volume_random);

            random = rand() % (most * 10) - most * 10;
            v->volume = CLAMP01(sound_gain(d->volume + random / 10, random % 10));
        } else {
            v->volume = sound_gain(d->volume, 0);
        }

        if (d->flags & 0x80) {
            signed char by = 0;
            signed char pan;
            signed char spread;

            if (d->pan_random)
                by = rand() % (d->pan_random * 2) - d->pan_random;
            pan = by + d->pan;
            v->pan = pan_value(pan);
            spread = -(float)d->pan_spread + (float)by;
            v->pan_spread = pan_value(spread);
        }
        VOICE_FLAGS(v)->streamed = sample->position >> 24;
        VOICE_FLAGS(v)->stereo = sample->position >> 25;
        if (VOICE_FLAG(v, bits_88, 1))
            VOICE_FLAGS(v)->directional = 0;
    } else {
        soft_voice_release(0);
        return -2;
    }

    if (user && ((sound_system.flags >> 4) & 1))
        v->user = user;
    v->state = 1;
    v->flags |= 1;
    if (VOICE_FLAG(v, bits_88, 7))
        v->flags |= 0x400;
    if (VOICE_FLAG(v, bits_88, 4))
        v->flags |= 0x800;
    if (VOICE_FLAG(v, bits_80, 59))
        v->flags |= 6;
    if (!VOICE_FLAG(v, bits_88, 2)) {
        v->serial = sound_voice_serial & 0x7fff;
        sound_voice_serial++;
    }
    return (v->serial << 16) | (v - sound_voices);
}
