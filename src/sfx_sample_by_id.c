/* sfx_sample_by_id 0x15c438: the sound-effect sample record whose id matches (a 16-bit id), or 0. */
#include "sound.h"

SfxSample *sfx_sample_by_id(int id)
{
    SfxSample *s = sfx_bank.samples;
    unsigned int i;
    short want = id;

    if (s == 0)
        return 0;
    for (i = 0; i < sfx_bank.count; i++, s++)
        if (s->id == want)
            return s;
    return 0;
}
