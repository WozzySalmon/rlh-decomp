/* sound_pan_step 0x15ca88: UNCHECKED (match_check.py: NO MATCH, 118 words differ, ours 135 words, original 137;
 * without the two pins the old pan and the channel word take other registers, and the shifts and stores around
 * them move; 2026-11-20: was a forced match, its two register pins and two empty asms dropped by the owner's rule
 * of 2026-11-19). The forced match's notes: the signed old pan came from an inline helper, the cl/tl declaration
 * order and the two pan copies were corrected, and an empty asm nudge kept the copies live.
 * Moves the voice's current pan (+0x10/+0x12, left and right) toward its target
 * (+0x00/+0x02) by at most sound_pan_speed (flag 0x10 jumps straight there), then sends it: on its SPU voice, and
 * on its stream channel(s) when it has a stream (stereo: one side to each voice).
 * The pins are nudges; they write no instructions. */
#include "sound.h"

static __inline__ int pan_signed(int x) { return (short)x; }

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
        unsigned short old_r = v->param_12;
        int dr = v->pan_target[1] - pan_signed(old_r);
        short tl = v->pan_target[0];
        short cl = v->param_10;
        int dl = tl - cl;
        unsigned int speed = sound_pan_speed;
        short sr, sl;
        unsigned int ur, ul;
        int nl;
        unsigned short cur_u;
        unsigned short cr;
        unsigned short tgt_r = v->pan_target[1];

        cr = old_r;
        dr = dr < 0 ? -dr : dr;
        dl = dl < 0 ? -dl : dl;
        ur = 0;
        if (dr >= speed)
            ur = speed;
        sr = ur;
        ul = speed;
        if (dl < speed)
            ul = 0;
        sl = ul;
        nl = (unsigned short)v->pan_target[0];
        cur_u = v->param_10;
        if (sl != 0) {
            if (cl < tl)
                v->param_10 = sl + cur_u;
            else
                v->param_10 = cur_u - sl;
        } else {
            v->param_10 = nl;
        }
        if (sr != 0) {
            if ((short)cr < (short)tgt_r)
                v->param_12 = sr + old_r;
            else {
                v->param_12 = old_r - sr;
            }
        } else {
            v->param_12 = tgt_r;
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
            sndcmd_voice_set_pan(v->voice, (unsigned short)v->param_10 & 0x7fff, (unsigned short)v->param_12 & 0x7fff);
        }
    } else {
        sndcmd_voice_set_pan(v->voice, (unsigned short)v->param_10 & 0x7fff, (unsigned short)v->param_12 & 0x7fff);
    }
    }
}
