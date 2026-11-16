/* soft_voice_update_effects 0x15d978: byte for byte the original's (match_check.py: MATCH, 2026-11-12, reads
 * bits_88 and the word after it as one signed 64-bit value for both tests, and returns out of each arm so the
 * stereo call is a sibling jump).
 * Turns the effects send on (bits_88 bit 5) or off for the voice's SPU voice, and its second one when stereo. */
#include "sound.h"

void soft_voice_update_effects(SoundVoice *v)
{
    if (v == 0)
        return;
    /* The original reads the two words at +0x88 as one 64-bit value and
     * shifts its low word down as an int (ld, dsll, dsra32; verified from
     * the words). Each arm returns after its stereo call, which turns it
     * into the original's sibling jump (verified: the words end both arms
     * with j). */
    if ((int)(*(long long *)&v->bits_88 >> 5) & 1) {
        sndcmd_fx_on(v->voice);
        if ((int)(*(long long *)&v->bits_88 >> 1) & 1)
            sndcmd_fx_on(v->voice2);
        return;
    } else {
        sndcmd_fx_off(v->voice);
        if ((int)(*(long long *)&v->bits_88 >> 1) & 1)
            sndcmd_fx_off(v->voice2);
        return;
    }
}
