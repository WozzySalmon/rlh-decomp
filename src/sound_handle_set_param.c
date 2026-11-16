/* sound_handle_set_param 0x160800: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * lookup is written out like sound_handle_stop's with the voice pool as OWN(0x40fb28) (gp-relative), and the
 * volume clamp is one nested ternary on f[0] read three times (the compiler loads it once and keeps the 0.0
 * constant in the lower float register)).
 * Sets one parameter of the handle's voice: 0 pan (value * 0.5, clamped -0.5..0.5), 1 volume (clamped 0..1), 3
 * position (xyz, w = 1), 4 the user word; 2 does nothing. value is a pointer (the user word is the pointer
 * itself). */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);   /* the voice pool (gp-relative here) */

int sound_handle_set_param(int handle, int param, void *value)
{
    SoundVoice *v;
    float *f = (float *)value;
    float x;
    unsigned int index;
    unsigned int serial;

    if (!(sound_system.flags & 1))
        return -4;
    index = handle & 0xffff;
    serial = (unsigned int)handle >> 16;
    if (sound_system.voice_count * 176 < index) {
        v = 0;
    } else {
        SoundVoice *found = sound_voices + index;

        v = 0;
        if (found == 0)
            goto check;
        if (found->serial != (int)serial)
            goto check;
        v = found->active ? found : 0;
    }
check:
    if (v == 0)
        return -3;
    if (value == 0)
        return -2;
    switch (param) {
    case 0:
        x = f[0] * 0.5f;
        if (x < -0.5f)
            v->pan = -0.5f;
        else if (0.5f < x)
            v->pan = 0.5f;
        else
            v->pan = x;
        break;
    case 1:
        v->volume = (f[0] < 0.0f) ? 0.0f : ((1.0f < f[0]) ? 1.0f : f[0]);
        break;
    case 2:
        break;
    case 3:
        v->position.x = f[0];
        v->position.y = f[1];
        v->position.z = f[2];
        v->position_w = 1.0f;
        break;
    case 4:
        v->user = (int)value;
        break;
    default:
        return -2;
    }
    return 0;
}
