/* sound_voice_stop 0x160fc8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the two
 * branches return after their calls, making both tail jumps, and the original reads bits_80 and bits_84 as one
 * 64-bit word (ld, dsrl32) with the result cast to unsigned int).
 * Stops the voice: its stream channel when stream-backed, else keys its SPU voice off. */
#include "sound.h"

void sound_voice_stop(SoundVoice *v)
{
    if (v == 0)
        return;
    /* the original reads bits_80 and bits_84 as one 64-bit word (ld) and tests bit 59 = bits_84's bit 27 */
    if ((unsigned int)(*(unsigned long long *)&v->bits_80 >> 59) & 1) {
        sndcmd_voice_stop(sound_streams[v->stream].channel);
        return;
    }
    sndcmd_voice_key_off(v->voice);
}
