/* sound_handle_state 0x160a60: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the header's
 * inline is written out in the file with the result in its own variable, leaving the voice pointer in v1 and the
 * result in a1).
 * The state of the handle's voice, or -1 when the handle is not valid.
 * -4 if sound is off. The lookup is sound.h's sound_voice_of_handle written out in the file, with its result in
 * its own variable: the header's one-expression return makes cc1 coalesce the voice pointer with the result,
 * while the original keeps them apart (v1 the pointer, a1 the result, movn a1,v1,v0).
 * OWN: sound_voices is gp-relative in the original. */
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

int sound_handle_state(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = voice_of_handle(handle);
    return v ? v->state : -1;
}
