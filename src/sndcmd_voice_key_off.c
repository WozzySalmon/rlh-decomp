/* sndcmd_voice_key_off 0x15adb8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since sndcmd_arg's argument is cut to a short in the call, as the original's sll/sra pair does). Command 4, keys an SPU voice off; -1 for a voice above 48. */
#include "sound.h"

int sndcmd_voice_key_off(int voice)
{
    if ((unsigned int)voice > 48)
        return -1;
    sndcmd_begin(4);
    sndcmd_arg((short)voice);
    sndcmd_send();
    return 0;
}
