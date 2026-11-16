/* sound_handle_stop 0x1604c8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the index and
 * serial computed after the sound-system guard, the lookup written out with a candidate pointer and a result that
 * each failing arm zeroes, and the last check as a goto to one shared return).
 * Sets the stop flag (0x20) on the handle's voice; -3 for an invalid handle, -4 if sound is off.
 * The voice lookup is sound_voice_of_handle (sound.h) written out against this file's own copy of the voice
 * array's pointer (the original reaches it gp-relative), with the candidate pointer and the result apart:
 * each failing path leaves the result 0 and the last check shares one return (verified: disassembly). */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);   /* the voice pool (verified: gp-relative here; the header's name) */

int sound_handle_stop(int handle)
{
    SoundVoice *v;
    unsigned int index;
    unsigned int serial;

    if (!(sound_system.flags & 1))
        return -4;
    index = handle & 0xffff;
    serial = (unsigned int)handle >> 16;
    if (sound_system.voice_count * 176 < index) {
        v = 0;
    } else {
        SoundVoice *found = sound_voices + index;

        v = 0;
        if (found == 0)
            goto check;
        if (found->serial != (int)serial)
            goto check;
        v = found->active ? found : 0;
    }
check:
    if (v != 0) {
        v->flags |= 0x20;
        return 0;
    }
    return -3;
}
