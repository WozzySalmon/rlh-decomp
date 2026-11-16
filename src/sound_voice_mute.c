/* sound_voice_mute 0x161010: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the flag is bit 1 of
 * the 8 bytes at +0x88 read as a long and shifted, and an early return before the second call makes it a sibling
 * call).
 * Sets the voice's pitch (and the second voice's, if stereo) to 0.
 * The original loads the 8 bytes at +0x88 (bits_88 and the pan after it) and takes bit 1 with a
 * 64-bit shift (ld, dsll, dsra32), so the flag is read through a long view of the field (verified). */
#include "sound.h"

void sound_voice_mute(SoundVoice *v)
{
    if (v == 0)
        return;
    sndcmd_voice_set_pitch(v->voice, 0);
    if (!((int)(*(long *)&v->bits_88 >> 1) & 1))
        return;
    sndcmd_voice_set_pitch(v->voice2, 0);
}
