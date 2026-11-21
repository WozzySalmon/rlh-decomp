/* sound_update 0x15e060: the per-frame update of every voice in the in-use list: calls the listener hook, steps
 * the master fade, then walks each voice through its states (1 waiting to start: gets its stream channel and SPU
 * voice(s) or is dropped; 2 waiting for the stream; 3 first play; 4 playing: volume, pan, doppler pitch, may go
 * back to 1 when silent; 6 a lip-sync voice waiting to be released back; 7 and others: nothing). */
#include "sound.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40fb20, void (*sound_listener_cb)(int arg, RwV3d *listener));
OWN(0x40fb24, int sound_listener_cb_arg);

void sound_update(void)
{
    SoundVoice *v;

    if ((sound_system.flags >> 3) & 1)
        sound_listener_cb(sound_listener_cb_arg, &sound_listener_position);
    if ((sound_system.flags >> 5) & 1)
        sound_master_fade_step();
    v = sound_voice_list;

    while (v != 0) {
        unsigned short flags;
        unsigned int state;
        SoundVoice *next;
        unsigned char *delay = (unsigned char *)&v->bits_88 + 2;   /* bits 16-23 of bits_88: a countdown that holds the voice back (verified) */

        if (*delay != 0) {
            *delay = *delay - 1;
            v = v->next;
            continue;
        }

        if ((v->bits_84 >> 25) & 1) {
            if (v->user != 0 && ((sound_system.flags >> 4) & 1)) {
                if (sound_user_present_cb(v->user) != 0)
                    sound_user_position_cb(v->user, &v->position);
                else
                    v->flags |= 0x20;
            }
        }
        flags = v->flags;

        if (flags & 0x80) {
            state = v->state;
            if (state == 4) {
                sound_voice_mute(v);
                flags = v->flags;
                state = v->state;
            }
            v->flags = flags & 0xff7f;
            v->saved_state = state;
            v->state = 6;
        }
        state = v->state;

        if (state == 1) {
            flags = v->flags;
            if (flags & 0x20)
                goto release;
            if ((v->bits_84 >> 25) & 1) {
                if ((v->bits_84 >> 31) & 1) {
                    if (sound_out_of_range(v))
                        goto skip;
                    if (sound_occluded(v))
                        goto skip;
                } else if (!((v->bits_84 >> 24) & 1)) {
                    if (sound_out_of_range(v))
                        goto release;
                }
                flags = v->flags;
            }
            if (flags & 4) {
                v->stream = stream_channel_alloc((v->bits_88 >> 1) & 1);
                if (v->stream == -1) {
                    if ((v->bits_88 >> 6) & 1)
                        goto skip;
                    goto release;
                }
                flags = v->flags & 0xfffb;
                v->flags = flags;
            }
            if (flags & 1) {
                v->voice = spu_voice_alloc();
                if (v->voice == -1) {
                    if ((v->bits_88 >> 6) & 1)
                        goto skip;
                    goto release;
                }
                if ((v->bits_88 >> 1) & 1) {
                    v->voice2 = spu_voice_alloc();
                    if (v->voice2 == -1)
                        goto skip;
                }
                flags = v->flags & 0xfffe;
                v->flags = flags;
            }
            if (flags & 2) {
                sound_voice_start(v);
                v->state = 2;
                v->flags = v->flags & 0xfffd;
                state = 2;
            } else {
                v->state = 3;
                state = 3;
            }
        }

        if (state == 2) {
            if (sound_streams[v->stream].byte_12 != 0) {
                v->state = 3;
                state = 3;
            }
        }

        if (state == 3) {
            flags = v->flags;
            if (flags & 0x20) {
                if (!((v->bits_84 >> 27) & 1))
                    goto release;
                sound_voice_mute(v);
                sound_voice_play(v);
                sound_voice_stop(v);
                v->state = 7;
                state = 7;
            } else if (flags & 0x10) {
                if (flags & 0x40) {
                    soft_voice_volume_ramp_step(v);
                    flags = v->flags;
                }
                if (flags & 0x400)
                    sound_occlusion_update(v);
                sound_positional_falloff(v);
                sound_pan_step(v);
                sound_voice_set_pitch(v);
                soft_voice_update_effects(v);
                sound_voice_play(v);
                v->state = 4;
                v->flags = v->flags & 0xffef;
                state = 4;
            }
        }

        if (state == 4) {
            flags = v->flags;
            if (flags & 0x20) {
                sound_voice_stop(v);
                v->state = 7;
                state = 7;
            } else {
                if (flags & 0x400) {
                    sound_occlusion_update(v);
                    flags = v->flags;
                }
                if (flags & 0x40)
                    soft_voice_volume_ramp_step(v);
                sound_positional_falloff(v);
                if ((v->bits_84 >> 31) & 1) {
                    flags = v->flags;
                    if (v->occlusion_gain == 0.0f || v->attenuation == 0.0f) {
                        /* silent: back to waiting, giving up its voices */
                        v->state = 1;
                        v->occlusion_gain = 1.0f;
                        v->flags = (flags | 0x11) & 0x7fff;
                        v->bits_88 &= ~0x200;
                        sound_voice_stop(v);
                        soft_voice_set_volume(v, 1.0f, *(int *)&sound_system.occlusion_fade);
                        v->voice2 = -1;
                        v->voice = -1;
                        goto skip;
                    }
                } else {
                    flags = v->flags;
                }
                if (flags & 0x800) {
                    float k = sound_system.doppler_scale * 340.0f;

                    v->pitch = (short)(int)((float)v->pitch_base * ((k + (v->doppler_prev - v->doppler_distance)) / k));
                    sound_voice_set_pitch(v);
                }
                sound_pan_step(v);
                state = v->state;
            }
        }

        if (state == 6) {
            flags = v->flags;
            if (flags & 0x100) {
                if (v->saved_state == 4) {
                    if (!(flags & 0x20)) {
                        sound_voice_restore_pitch(v);
                        flags = v->flags;
                    }
                }
                v->flags = flags & 0xfeff;
                v->state = (unsigned short)v->saved_state;
            }
        }
    skip:
        v = v->next;
        continue;
    release:
        next = v->next;
        soft_voice_release(v);
        v = next;
    }
}
