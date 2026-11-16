/* sound_voice_set_pitch 0x160ec8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sends the voice its stored pitch (nothing for a null voice). */
#include "sound.h"

void sound_voice_set_pitch(SoundVoice *v)
{
    if (v)
        sndcmd_voice_set_pitch(v->voice, v->pitch);
}
