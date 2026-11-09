/* sound_voice_get_state 0x15b660: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Returns the state byte of voice 0 to 48 from the voice table (sndcmd_voice_state), -1 when the voice number is above 48 (verified: the words; the unsigned compare is the original's sltiu). */
#include "sound.h"

int sound_voice_get_state(int voice)
{
    if ((unsigned int)voice > 48)
        return -1;
    return sndcmd_voice_state[voice];
}
