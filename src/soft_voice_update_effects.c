/* soft_voice_update_effects 0x15d978: turns the effects send on (bits_88 bit 5) or off for the voice's SPU voice, and its second one when stereo. */
#include "sound.h"

void soft_voice_update_effects(SoundVoice *v)
{
    if (v == 0)
        return;
    if ((v->bits_88 >> 5) & 1) {
        sndcmd_fx_on(v->voice);
        if ((v->bits_88 >> 1) & 1)
            sndcmd_fx_on(v->voice2);
    } else {
        sndcmd_fx_off(v->voice);
        if ((v->bits_88 >> 1) & 1)
            sndcmd_fx_off(v->voice2);
    }
}
