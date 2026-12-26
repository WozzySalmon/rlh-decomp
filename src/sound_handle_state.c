/* sound_handle_state 0x160a60: The state of the handle's voice, or -1 when the handle is not valid. -4 if sound is
 * off. The lookup is sound.h's sound_voice_of_handle written out in the file, with its result in its own variable: the
 * header's one-expression return makes cc1 coalesce the voice pointer with the result, while the original keeps them
 * apart (v1 the pointer, a1 the result, movn a1,v1,v0).
 * OWN: sound_voices is gp-relative in the original.
 * Written this way to match: the header's inline is written out in the file with the result in its own variable,
 * leaving the voice pointer in v1 and the result in a1. */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);

/* sound.h's check of a handle, with the result in its own variable (see above). */
VOICE_LOOKUP(voice_of_handle)

int sound_handle_state(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = voice_of_handle(handle);
    return v ? v->state : -1;
}
