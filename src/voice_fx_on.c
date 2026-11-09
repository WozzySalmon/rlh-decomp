/* voice_fx_on 0x160b50: UNCHECKED (match_check.py: NO MATCH, 31 words differ, ours 44 words, original 46; the block order of the handle lookup differs: the original falls through to the no-voice case and branches to the lookup, GCC here does the reverse, and its srl of the serial sits in a branch delay slot)
 * Turns the effects on for the handle's SPU voice, and its second voice when it is a stereo sound (verified:
 * disassembly, the same shape as voice_fx_off): -4 if sound is off, -3 if the handle names no live voice, else
 * 0. The handle lookup is written out (the original compares the index with voice_count * 176 and keeps its
 * own gp-relative copy of the voice array's pointer). */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);

/* sound_voice_of_handle (sound.h) written against this file's own copy of the voice array pointer. */
static __inline__ SoundVoice *voice_of_handle(int handle)
{
    unsigned int index = handle & 0xffff;
    unsigned int serial = (unsigned int)handle >> 16;
    SoundVoice *v;

    if (sound_system.voice_count * 176 < index)
        return 0;
    v = sound_voices + index;
    if (v == 0)
        return 0;
    if (v->serial != (int)serial)
        return 0;
    return v->active ? v : 0;
}

int voice_fx_on(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = voice_of_handle(handle);
    if (v == 0)
        return -3;
    sound_fx_on(v->voice);
    if ((v->bits_88 >> 1) & 1)
        sound_fx_on(v->voice2);
    return 0;
}
