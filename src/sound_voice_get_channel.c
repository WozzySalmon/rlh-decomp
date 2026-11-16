/* sound_voice_get_channel 0x15ba70: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; from the
 * matching trial).
 * Looks up a stream's channel in the 49-entry table sndcmd_voice_stream: -2 if the index is out of range, -1 if the
 * entry is 0xff (none), else the entry (verified: disassembly). */
#include "sound.h"

int sound_voice_get_channel(int stream)
{
    int v;

    if ((unsigned int)stream > 48)
        return -2;
    v = sndcmd_voice_stream[stream];
    if (v == 0xff)
        return -1;
    return v;
}
