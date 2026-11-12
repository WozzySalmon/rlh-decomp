/* sndcmd_voice_set_pan 0x15ac20: byte for byte the original's (match_check.py: MATCH, 2026-11-12, sndcmd_arg's 16-bit arguments: each volume goes through a (short) cast, giving the original's sll/sra).
 * Command 2, one voice's left and right volumes; -1 for a voice above 48.
 * Each volume goes through a short, as the original's sndcmd_arg takes 16-bit arguments (verified: the words). */
#include "sound.h"

int sndcmd_voice_set_pan(int voice, int left, int right)
{
    if ((unsigned int)voice > 48)
        return -1;
    sndcmd_begin(2);
    sndcmd_arg((short)voice);
    sndcmd_arg((short)left);
    sndcmd_arg((short)right);
    sndcmd_send();
    return 0;
}
