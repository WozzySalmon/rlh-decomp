/* sound_descriptor_volume 0x15fca0: makes a sound voice from a descriptor (the one sound_play starts): reuses a
 * playing voice of the same key and sound if flag 8 says so, else takes a soft voice; fills in its sound, flags
 * (positional, range, falloff kind, stereo, doppler...), random delay, pitch, volume and pans from the descriptor
 * and its sample; returns the handle (serial << 16 | index), -1 with no voice, -2 for no sound or sample, -4 if
 * sound is off. */
#include "sound.h"
#include "system.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40fb18, unsigned short sound_voice_serial);
OWN(0x40fb28, SoundVoice *sound_voices);

static unsigned int with_bit(unsigned int word, unsigned int bit, unsigned int value)
{
    return (word & ~(1u << bit)) | ((value & 1) << bit);
}

int sound_descriptor_volume(void *descriptor, int user)
{
    SoundDescriptor *d = descriptor;
    SoundVoice *v = 0;
    SfxSample *sample;
    unsigned int pitch;
    int vol_var, pitch_rand, pan_rand;
    unsigned int b84, b88;

    if (!(sound_system.flags & 1))
        return -4;
    if (d == 0) {
        soft_voice_release(0);
        return -2;
    }

    if (d->flags & 8) {
        SoundVoice *c;

        for (c = sound_voice_list; c != 0; c = c->next) {
            if (c->key != d->key)
                continue;
            if ((short)c->bits_84 != (int)(unsigned short)d->sound)
                continue;
            if (c->state != 4)
                continue;
            v = c;
            break;
        }
        if (v != 0)
            v->bits_88 |= 4;
    }
    if (v == 0) {
        v = soft_voice_alloc();
        if (v == 0)
            return -1;
    }
    *(unsigned short *)&v->bits_84 = d->sound;
    if (d->sound == 0) {
        soft_voice_release(v);
        return -2;
    }
    *(unsigned short *)&v->bits_80 = d->word_08;
    *((unsigned short *)&v->bits_80 + 1) = d->word_0a;
    *((unsigned char *)&v->bits_84 + 2) = (unsigned char)d->group;

    b84 = v->bits_84;
    b88 = v->bits_88 & ~0x100u;
    b84 = with_bit(b84, 25, d->flags >> 1);
    b88 |= ((d->flags >> 1) & 1) << 8;
    b84 = with_bit(b84, 24, d->flags);
    b84 = with_bit(b84, 26, d->flags >> 2);
    b84 = (b84 & ~(3u << 28)) | (((d->flags >> 11) & 3) << 28);
    b84 = with_bit(b84, 30, d->flags >> 5);
    b84 = with_bit(b84, 31, d->flags >> 6);
    b88 = with_bit(b88, 0, (d->flags & 0xff) >> 7);
    b88 = with_bit(b88, 4, d->flags >> 9);
    b88 = with_bit(b88, 5, d->flags >> 13);
    b88 = with_bit(b88, 6, d->flags >> 14);
    b88 = with_bit(b88, 7, d->flags >> 15);
    v->bits_84 = b84;
    v->bits_88 = b88;

    v->key = d->key;
    *((unsigned char *)&v->bits_88 + 3) = d->range;
    if (d->delay_random != 0)
        *((unsigned char *)&v->bits_88 + 2) = (unsigned char)(rand() % d->delay_random);
    else
        *((unsigned char *)&v->bits_88 + 2) = 0;

    pitch_rand = 0;
    if (d->pitch_random != 0)
        pitch_rand = (short)((rand() % (d->pitch_random * 2)) - (unsigned short)d->pitch_random);
    pitch = sound_pitch_table[d->pitch_index + 360 + pitch_rand];
    sample = sfx_sample_by_id(d->sound);
    if (sample == 0) {
        soft_voice_release(v);
        return -2;
    }
    v->pitch = v->pitch_base = (int)sample->pitch_rate * (int)pitch / 48000;

    vol_var = (signed char)(d->flags >> 16);
    if (vol_var == 0) {
        v->volume = sound_gain(d->volume, 0);
    } else {
        int rem, steps, tenths;
        float g;

        if (vol_var < 0)
            vol_var = -vol_var;
        vol_var = (unsigned short)vol_var;
        rem = (rand() % (vol_var * 10)) - vol_var * 10;
        rem = (short)rem;
        steps = rem / 10;
        tenths = rem % 10;
        g = sound_gain(d->volume + steps, tenths);
        if (g < 0.0f) {
            g = 0.0f;
        } else {
            g = sound_gain(d->volume + steps, tenths);
            if (1.0f < g) {
                g = 1.0f;
            } else {
                g = sound_gain(d->volume + steps, tenths);
            }
        }
        v->volume = g;
    }

    if (d->flags & 0x80) {
        int pan, spread;

        pan_rand = 0;
        if (d->pan_random != 0)
            pan_rand = (signed char)((rand() % (d->pan_random * 2)) - (unsigned char)d->pan_random);
        pan = (signed char)(pan_rand + d->pan);
        if (pan < -64)
            v->pan = -0.5f;
        else if (pan > 64)
            v->pan = 0.5f;
        else
            v->pan = (float)pan * 0.0078125f;
        spread = (signed char)(int)((float)pan_rand + -(float)d->pan_spread);
        if (spread < -64)
            v->pan_spread = -0.5f;
        else if (spread > 64)
            v->pan_spread = 0.5f;
        else
            v->pan_spread = (float)spread * 0.0078125f;
    }

    b84 = with_bit(v->bits_84, 27, sample->position >> 24);
    b88 = (v->bits_88 & ~2u) | (((sample->position >> 25) & 1) << 1);
    if ((b88 >> 1) & 1)
        b88 &= ~0x100u;
    v->bits_84 = b84;
    v->bits_88 = b88;

    if (user != 0 && ((sound_system.flags >> 4) & 1))
        v->user = user;
    v->state = 1;
    v->flags |= 1;
    if ((v->bits_88 >> 7) & 1)
        v->flags |= 0x400;
    if ((v->bits_88 >> 4) & 1)
        v->flags |= 0x800;
    if ((v->bits_84 >> 27) & 1)
        v->flags |= 6;
    if (!((v->bits_88 >> 2) & 1)) {
        unsigned short n = sound_voice_serial;

        sound_voice_serial = n + 1;
        v->serial = n & 0x7fff;
    }
    return (v->serial << 16) | (v - sound_voices);
}
