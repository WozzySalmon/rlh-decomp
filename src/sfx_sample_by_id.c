/* sfx_sample_by_id 0x15c438: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since using
 * sfx_bank.samples (no local) makes the address base take v1 and the samples load v0, the loop strength reduction
 * making the id address and the returned sample two 32-byte givs).
 * The sound-effect sample record whose id matches (a 16-bit id), or 0. */
#include "sound.h"

SfxSample *sfx_sample_by_id(int id)
{
    short want = id;
    unsigned int i;

    if (sfx_bank.samples == 0)
        return 0;
    for (i = 0; i < sfx_bank.count; i++)
        if (sfx_bank.samples[i].id == want)
            return sfx_bank.samples + i;
    return 0;
}
