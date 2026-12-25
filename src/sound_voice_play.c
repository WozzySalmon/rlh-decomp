/* sound_voice_play 0x160ee8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * stream-backed test reads the 64-bit word at +0x80 (bit 59) and the kind the same word (bits 60-61), the stereo
 * flag bit 1 of the 64-bit word at +0x88, and an explicit return at the end of the stream arm makes both calls
 * sibling jumps).
 * Starts the voice; a stream-backed one (bits_84 bit 27) keys on its stream channel and, if stereo, the second; otherwise sends the SPU play command.
 * The original reads the flags as 64-bit words: bits 27 of bits_84 out of the pair at +0x80, and the stereo bit 1 of the pair at +0x88 (ld, dsll/dsrl, dsra32), and its bit 28-29 kind comes from the same pair at +0x80 (inferred). The `return` after them is what makes both calls sibling jumps (verified). */
#include "sound.h"

void sound_voice_play(SoundVoice *v)
{
    unsigned long long bits;

    if (v == 0)
        return;
    bits = *(unsigned long long *)&v->bits_80;
    if ((int)(bits >> 59) & 1) {
        sndcmd_stream_key_on(sound_streams[v->stream].channel);
        if ((int)(*(long *)&v->bits_88 >> 1) & 1)
            sndcmd_stream_key_on(sound_streams[v->stream].channel2);
        return;
    }
    sndcmd_voice_play((short)v->bits_84, v->voice, v->pan_left, v->pan_right, v->pitch,
                      ((int)(bits >> 60) & 3) == 2 ? 15 : 5, 8);
}
