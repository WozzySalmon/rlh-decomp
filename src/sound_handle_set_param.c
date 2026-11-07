/* sound_handle_set_param 0x160800: sets one parameter of the handle's voice: 0 pan (value * 0.5, clamped -0.5..0.5), 1 volume (clamped 0..1), 3 position (xyz, w = 1), 4 the user word; 2 does nothing. value is a pointer (the user word is the pointer itself). */
#include "sound.h"

int sound_handle_set_param(int handle, int param, void *value)
{
    SoundVoice *v;
    float *f = (float *)value;
    float x;

    if (!(sound_system.flags & 1))
        return -4;
    v = sound_voice_of_handle(handle);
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
        x = f[0];
        if (x < 0.0f)
            v->volume = 0.0f;
        else if (1.0f < x)
            v->volume = 1.0f;
        else
            v->volume = x;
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
