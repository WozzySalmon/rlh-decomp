/* sound_handle_status 0x160ae0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * header's inline is written out in the file with the result in its own variable, which leaves the voice in a1 as
 * the original does, without inline assembly).
 * 1 while the handle refers to a live voice, else 0; -4 when the sound system is not
 * initialised.
 * It leaves a1 = the voice (0 if none; &sound_system when not initialised) and the caller oneshot_prefetch prints that
 * register with debug_printf's "%d" without passing it, so the debug text compares it (verified). The lookup below is
 * sound.h's sound_voice_of_handle written out in the file: its result variable is what a1 gets, so the value stays
 * there without inline assembly (the header's inline coalesces the pointer with the result, and the original keeps
 * them apart). OWN: sound_voices is gp-relative in the original. */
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

int sound_handle_status(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = voice_of_handle(handle);
    return v != 0;
}
