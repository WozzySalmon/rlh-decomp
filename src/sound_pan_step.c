/* sound_pan_step 0x15ca88: byte for byte the original's (match_check.py: MATCH, 2026-11-24).
 * Moves the voice's current pan (+0x10/+0x12, left and right) toward its target
 * (+0x00/+0x02) by at most sound_pan_speed (flag 0x10 jumps straight there), then sends it: on its SPU voice, and
 * on its stream channel(s) when it has a stream (stereo: one side to each voice). */
#include "sound.h"

OWN(0x40fb44, unsigned short sound_pan_speed);

void sound_pan_step(SoundVoice *v)
{
    if (v != 0) {
    if (v->flags & 0x10) {
        v->param_10 = v->pan_target[0];
        v->param_12 = v->pan_target[1];
        v->param_14 = v->pan_target[2];
        v->param_16 = v->pan_target[3];
    } else {
        unsigned short speed = sound_pan_speed;
        int dr = v->pan_target[1] - (short)(unsigned short)v->param_12;
        int dl = v->pan_target[0] - v->param_10;
        short sr, sl;
        unsigned int ur, ul;

        dr = dr < 0 ? -dr : dr;
        dl = dl < 0 ? -dl : dl;
        ur = 0;
        if ((unsigned int)dr >= speed)
            ur = speed;
        sr = ur;
        ul = speed;
        if ((unsigned int)dl < speed)
            ul = 0;
        sl = ul;
        if (sl != 0) {
            if (v->param_10 < v->pan_target[0])
                v->param_10 += sl;
            else
                v->param_10 -= sl;
        } else {
            v->param_10 = v->pan_target[0];
        }
        if (sr != 0) {
            if (v->pan_target[1] > v->param_12)
                v->param_12 += sr;
            else
                v->param_12 -= sr;
        } else {
            v->param_12 = v->pan_target[1];
        }
    }
    if (v->stream != -1) {
        if ((int)(*(long *)&v->bits_88 >> 1) & 1) {
            sndcmd_stream_set_volumes(sound_streams[v->stream].channel, v->param_10, 0, 0);
            sndcmd_voice_set_pan(v->voice, v->param_10, 0);
            sndcmd_stream_set_volumes(sound_streams[v->stream].channel2, 0, v->param_12, 0);
            sndcmd_voice_set_pan(v->voice2, 0, v->param_12);
        } else {
            sndcmd_stream_set_volumes(sound_streams[v->stream].channel, v->param_10, v->param_12, 0);
            sndcmd_voice_set_pan(v->voice, (unsigned short)v->param_10 & 0x7fff,
                                 (unsigned short)v->param_12 & 0x7fff);
        }
    } else {
        sndcmd_voice_set_pan(v->voice, (unsigned short)v->param_10 & 0x7fff, (unsigned short)v->param_12 & 0x7fff);
    }
    }
}
