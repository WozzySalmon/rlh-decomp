/* sndcmd_streamer_init 0x15aed8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sound command 12 with three 16-bit arguments (the mode byte, the file-table size and the sound-table size per the port's note; the header's names are inferred). Each goes through a short because the original's sndcmd_arg takes a short (inferred: sll/sra 16 before each call; the header says int). The export's range runs 3 words past the function (dead/alignment). */
#include "sound.h"

void sndcmd_streamer_init(int a0, unsigned int stream_count, int a2)
{
    sndcmd_begin(12);
    sndcmd_arg((short)a0);
    sndcmd_arg((short)stream_count);
    sndcmd_arg((short)a2);
    sndcmd_send();
}
