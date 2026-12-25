/* sound_update 0x15e060: byte for byte the original's (match_check.py: MATCH, 2026-12-24, written plainly, state 4
 * set through an inline helper that takes the address of the caller's copy, and the -1 of the stream test in a local
 * set twice, which the loop pass leaves in place).
 * The per-frame update of every voice in the in-use list: calls the listener hook, steps
 * the master fade, then walks each voice through its states (1 waiting to start: gets its stream channel and SPU
 * voice(s) or is dropped; 2 waiting for the stream; 3 first play; 4 playing: volume, pan, doppler pitch, may go
 * back to 1 when silent; 6 a lip-sync voice waiting to be released back; 7 and others: nothing). */
#include "sound.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40fb20, void (*sound_listener_cb)(int arg, RwV3d *listener));
OWN(0x40fb24, int sound_listener_cb_arg);

/* whether the voice has a stream that is ready */
static __inline__ int voice_stream_ready(SoundVoice *v)
{
    if (v) {
        if (sound_streams[v->stream].byte_12)
            return 1;
        return 0;
    }
    return 0;
}

/* the voice's state, and the caller's copy of it (inferred: the original takes the copy's address where the state becomes 4) */
static __inline__ void voice_set_state(SoundVoice *v, unsigned int *state, unsigned int s)
{
    v->state = s;
    *state = s;
}

void sound_update(void)
{
    SoundVoice *v;
    SoundVoice *next;
    unsigned int state;

    if ((sound_system.flags >> 3) & 1)
        sound_listener_cb(sound_listener_cb_arg, &sound_listener_position);
    if ((sound_system.flags >> 5) & 1)
        sound_master_fade_step();
    v = sound_voice_list;
    while (v) {
        if (VOICE_FLAGS(v)->delay) {
            VOICE_FLAGS(v)->delay--;
            goto skip;
        }
        if (VOICE_FLAG(v, bits_80, 57) && v->user && ((sound_system.flags >> 4) & 1)) {
            if (sound_user_present_cb(v->user))
                sound_user_position_cb(v->user, &v->position);
            else
                v->flags |= 0x20;
        }
        if (v->flags & 0x80) {
            if (v->state == 4)
                sound_voice_mute(v);
            v->flags &= ~0x80;
            v->saved_state = v->state;
            v->state = 6;
        }
        state = v->state;
        if (state == 1) {
            if (v->flags & 0x20)
                goto release;
            if (VOICE_FLAG(v, bits_80, 57)) {
                if (VOICE_FLAG(v, bits_80, 63)) {
                    if (sound_out_of_range(v))
                        goto skip;
                    if (!sound_occluded(v))
                        goto ready;
                    goto skip;
                } else if (!VOICE_FLAG(v, bits_80, 56) && sound_out_of_range(v)) {
                    goto release;
                }
            }
ready:
            if ((v->flags & 4) && v) {
                int none = 0;       /* set twice, here and below, which keeps the -1 inside the loop as in the original; why it was so is open */

                v->stream = stream_channel_alloc(VOICE_FLAG(v, bits_88, 1));
                none = -1;
                if (v->stream == none) {
wait:
                    if (VOICE_FLAG(v, bits_88, 6))
                        goto skip;
                    goto release;
                }
                v->flags &= ~4;
            }
            if (v->flags & 1) {
                int none = -1;

                v->voice = spu_voice_alloc(none);
                if (v->voice == none)
                    goto wait;
                if (VOICE_FLAG(v, bits_88, 1)) {
                    v->voice2 = spu_voice_alloc(none);
                    if (v->voice2 == none)
                        goto skip;
                }
                v->flags &= ~1;
            }
            if (v->flags & 2) {
                sound_voice_start(v);
                v->state = 2;
                state = 2;
                v->flags &= ~2;
            } else {
                v->state = 3;
                state = 3;
            }
        }
        if (state == 2) {
            if (voice_stream_ready(v)) {
                v->state = 3;
                state = 3;
            }
        }
        if (state == 3) {
            if (v->flags & 0x20) {
                if (VOICE_FLAG(v, bits_80, 59)) {
                    sound_voice_mute(v);
                    sound_voice_play(v);
                    sound_voice_stop(v);
                    v->state = 7;
                    state = 7;
                } else {
release:
                    next = v;
                    v = v->next;
                    soft_voice_release(next);
                    goto again;
                }
            } else if (v->flags & 0x10) {
                if (v->flags & 0x40)
                    soft_voice_volume_ramp_step(v);
                if (v->flags & 0x400)
                    sound_occlusion_update(v);
                sound_positional_falloff(v);
                sound_pan_step(v);
                sound_voice_set_pitch(v);
                soft_voice_update_effects(v);
                sound_voice_play(v);
                voice_set_state(v, &state, 4);
                v->flags &= ~0x10;
            }
        }
        if (state == 4) {
            if (v->flags & 0x20) {
                sound_voice_stop(v);
                v->state = 7;
                state = 7;
            } else {
                if (v->flags & 0x400)
                    sound_occlusion_update(v);
                if (v->flags & 0x40)
                    soft_voice_volume_ramp_step(v);
                sound_positional_falloff(v);
                if (VOICE_FLAG(v, bits_80, 63) && (v->occlusion_gain == 0.0f || v->attenuation == 0.0f)) {
                    v->state = 1;
                    v->occlusion_gain = 1.0f;
                    v->flags |= 0x11;
                    v->flags &= ~0x8000;
                    VOICE_FLAGS(v)->occluded = 0;
                    sound_voice_stop(v);
                    soft_voice_set_volume(v, 1.0f, sound_system.occlusion_fade);
                    v->voice = -1;
                    v->voice2 = -1;
                    goto skip;
                }
                if (v->flags & 0x800) {
                    if (v) {
                        float speed = sound_system.doppler_scale * 340.0f;

                        v->pitch = v->pitch_base * ((speed + (v->doppler_prev - v->doppler_distance)) / speed);
                    }
                    sound_voice_set_pitch(v);
                }
                sound_pan_step(v);
                state = v->state;
            }
        }
        if (state == 6) {
            if (v->flags & 0x100) {
                if (v->saved_state == 4 && !(v->flags & 0x20))
                    sound_voice_restore_pitch(v);
                v->flags &= ~0x100;
                v->state = v->saved_state;
            }
        }
skip:
        v = v->next;
again:;
    }
}
