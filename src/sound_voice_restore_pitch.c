/* sound_voice_restore_pitch 0x161070: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * original reads the two words at +0x88 as a signed 64-bit value and shifts the low word down as an int (ld, dsll,
 * dsra32), and it writes the stereo call as the last statement of an if arm (a sibling call, j), not as an early
 * return guard).
 * Sends the stored pitch to the voice (and the second voice, if stereo) after a mute. */
#include "sound.h"

void sound_voice_restore_pitch(SoundVoice *v)
{
    if (v) {
        sndcmd_voice_set_pitch(v->voice, v->pitch);
        /* the original reads the two words at +0x88 as one 64-bit value
         * (ld, dsll, dsra32; verified from the words) and tests bit 1
         * of its low word: the voice is stereo */
        if ((int)(*(long long *)&v->bits_88 >> 1) & 1)
            sndcmd_voice_set_pitch(v->voice2, v->pitch);
    }
}
