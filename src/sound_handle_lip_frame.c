/* sound_handle_lip_frame 0x160678: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the lookup is
 * this file's own inline with a v = 0 of its own in each failure path, the voice taken only when active, and the
 * success as the if arm before one shared return -3; sound_voices is OWN).
 * Marks the handle's voice as wanting a lip frame (flag 0x100), only while it is
 * in state 6.
 *
 * The lookup is this file's own copy of the header's inline, in the shape the original's words need: the range
 * test's failure carries a `v = 0` of its own and so does the one that starts after the pointer is built (one copy
 * ends in each branch's delay slot), the voice is taken only when it is active (a movn), and the success is the
 * `if` arm with one `return -3` after it. sound_voices is OWN: the original reads it gp-relative. */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);

static __inline__ SoundVoice *lip_frame_voice_of_handle(int handle)
{
    unsigned int index = handle & 0xffff;
    unsigned int serial = (unsigned int)handle >> 16;
    SoundVoice *v;
    SoundVoice *p;

    if (sound_system.voice_count * 176 < index) {
        v = 0;
        goto done;
    }
    p = sound_voices + index;
    v = 0;
    if (p == 0)
        goto done;
    if (p->serial != (int)serial)
        goto done;
    if (p->active)
        v = p;
done:
    return v;
}

int sound_handle_lip_frame(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = lip_frame_voice_of_handle(handle);
    if (v != 0 && v->state == 6) {
        v->flags |= 0x100;
        return 0;
    }
    return -3;
}
