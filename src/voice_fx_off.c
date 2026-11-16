/* voice_fx_off 0x160c08: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the handle lookup
 * written out against this file's own gp-relative voice array (OWN), the serial kept in a local, v set to 0 in the
 * range-fail arm and again after the pointer load, and the stereo bit read as the doubleword at +0x88).
 * Turns the effects off on the handle's SPU voice, and its second voice when stereo.
 * voice_fx_on's file owns the voice array (its own gp-relative pointer, as there), so the handle lookup is
 * written out here: the original compares the index with voice_count * 176 and keeps its own copy (verified:
 * disassembly). */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);          /* the voice pool (verified: gp-relative here; the header's name) */

/* sound_voice_of_handle (sound.h) against this file's own copy of the voice array pointer. */
static __inline__ SoundVoice *voice_of_handle(int handle)
{
    unsigned int index = handle & 0xffff;
    int serial = (int)((unsigned int)handle >> 16);
    SoundVoice *v;
    SoundVoice *w;

    /* v is cleared in both arms: each clear is one of the original's branch delay slots. */
    if (sound_system.voice_count * 176 < index) {
        v = 0;
    } else {
        w = sound_voices + index;
        v = 0;
        if (w != 0 && w->serial == serial)
            v = w->active ? w : 0;
    }
    return v;
}

int voice_fx_off(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = voice_of_handle(handle);
    if (v == 0)
        return -3;
    sound_fx_off(v->voice);
    /* the original loads the doubleword at +0x88 and takes bit 1 (verified: disassembly) */
    if ((int)(*(unsigned long long *)&v->bits_88 >> 1) & 1)
        sound_fx_off(v->voice2);
    return 0;
}
