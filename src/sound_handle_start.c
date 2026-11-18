/* sound_handle_start 0x160428: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the header's
 * inline is written out in the file with the result in its own variable, so the voice pointer stays in v1 and the
 * result in a1 as the original has it).
 * Sets the start flag (0x10) on the handle's voice; -3 for an invalid handle (after a
 * no-op soft_voice_release(0)), -4 if sound is off.
 * The lookup is sound.h's sound_voice_of_handle written out in the file: as the header's inline it coalesces the
 * voice pointer with its result, and the original keeps them apart (v1 the pointer, a1 the result, movn a1,v1,v0;
 * the result variable is the one a1 gets). OWN: sound_voices is gp-relative in the original. */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);

/* sound.h's check of a handle, with the result in its own variable (see above). */
static __inline__ SoundVoice *voice_of_handle(int handle)
{
    unsigned int index = handle & 0xffff;      /* the handle's low half */
    unsigned int serial = (unsigned int)handle >> 16;
    SoundVoice *t;
    SoundVoice *found;

    if (sound_system.voice_count * 176 < index) {
        found = 0;
        goto out;
    }
    t = sound_voices + index;
    found = 0;
    if (t == 0)
        goto out;
    if (t->serial != (int)serial)
        goto out;
    if (t->active)
        found = t;
out:
    return found;
}

int sound_handle_start(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = voice_of_handle(handle);
    if (v != 0) {
        v->flags |= 0x10;
        return 0;
    }
    soft_voice_release(0);
    return -3;
}
