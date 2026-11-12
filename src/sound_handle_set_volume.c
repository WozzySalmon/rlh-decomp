/* sound_handle_set_volume 0x160710: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * two-sided clamp is the upper test as the outer arm with its limit in a named local whose + 1 folds into the
 * compare, the lookup is written out like sound_handle_stop's, and soft_voice_set_volume's prototype is
 * (SoundVoice *v, float gain, int ramp): its argument-move order is the original's).
 * Sets the handle's voice volume from a decibel step (clamped -40..6) via the gain table, unless the voice has
 * flag 0x200; ramp must be nonzero. -4 if sound is off, -2 for a zero ramp or a voice flagged 0x200, -3 for a bad
 * handle.
 * The voice lookup is sound_voice_of_handle (sound.h) written out against this file's own copy of the voice
 * array's pointer (the original reaches it gp-relative), with the candidate pointer and the result apart: each
 * failing path leaves the result 0 and the last check shares one return (verified: disassembly, the same shape as
 * sound_handle_stop). */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);   /* the voice pool (verified: gp-relative here; the header's name) */

int sound_handle_set_volume(int handle, int db, int ramp)
{
    SoundVoice *v;
    unsigned int index;
    unsigned int serial;
    float gain;

    if (!(sound_system.flags & 1))
        return -4;
    if (ramp == 0)
        return -2;
    if (db >= -40) {
        /* The gain table's last row: a named limit with the + 1 in the test leaves 6 in a register for the
         * conditional move and folds the test itself into slti (verified: only that form gives the original's
         * addiu v1,zero,6 / slti v0,a0,7 / movz a0,v1,v0). */
        int top = 6;

        if (db >= top + 1)
            db = top;
    } else
        db = -40;
    gain = sound_gain(db, 0);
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
        if (v->flags & 0x200)
            return -2;
        soft_voice_set_volume(v, gain, ramp);
        return 0;
    }
    return -3;
}
