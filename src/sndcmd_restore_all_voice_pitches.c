/* sndcmd_restore_all_voice_pitches 0x15ae98: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * Command 11, writes back the pitches command 10 saved. */
#include "sound.h"

void sndcmd_restore_all_voice_pitches(void)
{
    sndcmd_begin(11);
    sndcmd_send();
}
