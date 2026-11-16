/* sound_pan_step 0x15ca88: moves the voice's current pan (+0x10/+0x12, left and right) toward its target
 * (+0x00/+0x02) by at most sound_pan_speed (flag 0x10 jumps straight there), then sends it: on its SPU voice, and
 * on its stream channel(s) when it has a stream (stereo: one side to each voice). */
#include "sound.h"

void sound_pan_step(SoundVoice *v)
{
    short cur_l, cur_r;
    int step_l, step_r;
    SoundStream *st;

    if (v == 0)
        return;
    if (v->flags & 0x10) {
        v->param_10 = v->pan_target[0];
        v->param_12 = v->pan_target[1];
        v->param_14 = v->pan_target[2];
        v->param_16 = v->pan_target[3];
    } else {
        short old_r = v->param_12;
        int dr = v->pan_target[1] - old_r;
        int dl = v->pan_target[0] - v->param_10;
        unsigned int speed = sound_pan_speed;
        short sl, sr;
        unsigned short new_l;

        if (dr < 0)
            dr = -dr;
        if (dl < 0)
            dl = -dl;
        sr = (short)(dr < speed ? 0 : speed);
        sl = (short)(dl < speed ? 0 : speed);
        if (sl != 0) {
            if (v->param_10 < v->pan_target[0])
                new_l = sl + (unsigned short)v->param_10;
            else
                new_l = (unsigned short)v->param_10 - sl;
        } else {
            new_l = (unsigned short)v->pan_target[0];
        }
        v->param_10 = new_l;
        if (sr != 0) {
            if (old_r < (short)v->pan_target[1])
                v->param_12 = sr + (unsigned short)old_r;
            else
                v->param_12 = (unsigned short)old_r - sr;
        } else {
            v->param_12 = v->pan_target[1];
        }
    }
    if (v->stream == -1) {
        sndcmd_voice_set_pan(v->voice, (unsigned short)v->param_10 & 0x7fff, (unsigned short)v->param_12 & 0x7fff);
        return;
    }
    st = &sound_streams[v->stream];
    if ((v->bits_88 >> 1) & 1) {
        sndcmd_stream_set_volumes(st->channel, v->param_10, 0, 0);
        sndcmd_voice_set_pan(v->voice, v->param_10, 0);
        st = &sound_streams[v->stream];
        sndcmd_stream_set_volumes(st->channel2, 0, v->param_12, 0);
        sndcmd_voice_set_pan(v->voice2, 0, v->param_12);
    } else {
        sndcmd_stream_set_volumes(st->channel, v->param_10, v->param_12, 0);
        sndcmd_voice_set_pan(v->voice, (unsigned short)v->param_10 & 0x7fff, (unsigned short)v->param_12 & 0x7fff);
    }
}
