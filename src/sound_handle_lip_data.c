/* sound_handle_lip_data 0x1605e0: Marks the handle's voice as wanting lip data (flag 0x80), unless it is in state 6.
 *
 * The lookup is this file's own copy of the header's inline, in the shape the original's words need: the range
 * test's failure carries a `v = 0` of its own and so does the one that starts after the pointer is built (one copy
 * ends in each branch's delay slot), the voice is taken only when it is active (a movn), and the success is the
 * `if` arm with one `return -3` after it. sound_voices is OWN: the original reads it gp-relative.
 * Written this way to match: the lookup is this file's own inline with a v = 0 of its own in each failure path and the
 * voice taken only when active, and sound_voices is OWN. */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);

VOICE_LOOKUP(voice_of_handle)

int sound_handle_lip_data(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = voice_of_handle(handle);
    if (v != 0 && v->state != 6) {
        v->flags |= 0x80;
        return 0;
    }
    return -3;
}
