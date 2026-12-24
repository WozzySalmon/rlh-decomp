/* sound_update 0x15e060: closer start text, written plainly: 317 positional, really those two.
 * What is left has two causes (2026-12-24, from GCC's own -dL dump):
 * 1. The original keeps -1 in a register of its own at each use; ours moves it out of the loop. The loop pass runs
 *    twice and moves a constant when 64 * uses * life >= the loop's instruction count then. Ours counts 377 the second
 *    time; from 385 on it stays put, as the original's does. A constant used in two basic blocks is never moved either.
 * 2. State 4's `li a2,4` is `move a2,s2` in the original: the 4 was in a register the first cse pass couldn't see
 *    through. `int s = 4; DEBUG_STUB(); v->state = s; state = s;` gives the move, but in the wrong order.
 * Tried without effect: bit-field flags, helpers with a null check, C++, a state macro, a local for the flags. */
#include "sound.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40fb20, void (*sound_listener_cb)(int arg, RwV3d *listener));
OWN(0x40fb24, int sound_listener_cb_arg);

static __inline__ int voice_stream_ready(SoundVoice *v)
{
    if (v) {
        if (sound_streams[v->stream].byte_12)
            return 1;
        return 0;
    }
    return 0;
}
static __inline__ void voice_doppler(SoundVoice *v)
{
    if (v) {
        float speed = sound_system.doppler_scale * 340.0f;

        v->pitch = v->pitch_base * ((speed + (v->doppler_prev - v->doppler_distance)) / speed);
    }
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
            { v = v->next; continue; }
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
                {
                    next = v;
                    v = v->next;
                    soft_voice_release(next);
                    continue;
                    }
            if (VOICE_FLAG(v, bits_80, 57)) {
                if (VOICE_FLAG(v, bits_80, 63)) {
                    if (sound_out_of_range(v) || sound_occluded(v))
                        { v = v->next; continue; }
                } else if (!VOICE_FLAG(v, bits_80, 56) && sound_out_of_range(v)) {
                    {
                    next = v;
                    v = v->next;
                    soft_voice_release(next);
                    continue;
                    }
                }
            }
            if ((v->flags & 4) && v) {
                v->stream = stream_channel_alloc(VOICE_FLAG(v, bits_88, 1));
                if (v->stream == -1) {
                    if (VOICE_FLAG(v, bits_88, 6))
                        { v = v->next; continue; }
                    {
                    next = v;
                    v = v->next;
                    soft_voice_release(next);
                    continue;
                    }
                }
                v->flags &= ~4;
            }
            if (v->flags & 1) {
                v->voice = spu_voice_alloc(-1);
                if (v->voice == -1)
                {
                    if (VOICE_FLAG(v, bits_88, 6))
                        { v = v->next; continue; }
                    {
                    next = v;
                    v = v->next;
                    soft_voice_release(next);
                    continue;
                    }
                }
                if (VOICE_FLAG(v, bits_88, 1)) {
                    v->voice2 = spu_voice_alloc(-1);
                    if (v->voice2 == -1)
                        { v = v->next; continue; }
                }
                v->flags &= ~1;
            }
            if (v->flags & 2) {
                sound_voice_start(v);
                { v->state = 2; state = 2; }
                v->flags &= ~2;
            } else {
                { v->state = 3; state = 3; }
            }
        }
        if (state == 2) {
            if (voice_stream_ready(v))
                { v->state = 3; state = 3; }
        }
        if (state == 3) {
            if (v->flags & 0x20) {
                if (VOICE_FLAG(v, bits_80, 59)) {
                    sound_voice_mute(v);
                    sound_voice_play(v);
                    sound_voice_stop(v);
                    { v->state = 7; state = 7; }
                } else {
                    next = v;
                    v = v->next;
                    soft_voice_release(next);
                    continue;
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
                { v->state = 4; state = 4; }
                v->flags &= ~0x10;
            }
        }
        if (state == 4) {
            if (v->flags & 0x20) {
                sound_voice_stop(v);
                { v->state = 7; state = 7; }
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
                    v->voice2 = v->voice = -1;
                    { v = v->next; continue; }
                }
                if (v->flags & 0x800) {
                    voice_doppler(v);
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
        v = v->next;
    }
}
