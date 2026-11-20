/* stream_channel_alloc 0x15c328: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 60 words, original 60;
 * the 2 is built one word later, and the stream table's address goes to v0 where the original uses v1; 2026-11-20:
 * was a forced match, its two register pins and two empty asms dropped by the owner's rule of 2026-11-19). The
 * forced match's notes: the for(;;) body shape put the free claim block ahead of its test; an empty asm at
 * free_body stopped the stride hoist, an input-only asm on the peel constant moved addiu v1,2 ahead of the flags
 * load, and a v1-pinned global base with the product-first sum gave the original's claim registers.
 * Claims a stream (sets bit 0 of its flags): the first free one, or with a nonzero
 * argument the first whose flags & 3 == 2; returns its index, -1 none, -4 sound not initialised. */
#include "sound.h"

int stream_channel_alloc(int prefer_kind2)
{
    unsigned int i;
    int found = -1;
    SoundStream *s;
    SoundStream *p;

    if (!(sound_system.flags & 1))
        return -4;
    if (sound_system.stream_count != 0) {
        i = 0;
        s = sound_streams;
        if (!prefer_kind2)
            goto free_body;
        {
            int k = 2;
            if ((s[0].flags & 3) != k)
                goto increment;
        }
        s[0].byte_12 = 0;
        found = 0;
        p = sound_streams;
        goto claim;
    for (;;) {
    free_body:
        if ((s[i].flags & 7) == 0) {
            SoundStream *gg;
            s[i].byte_12 = 0;
            found = i;
            gg = sound_streams;
            p = (SoundStream *)((i * sizeof(SoundStream)) + (unsigned int)gg);
            goto claim;
        }
    increment:
        i++;
        if (i >= sound_system.stream_count)
            goto out;
        if (!prefer_kind2)
            goto free_body;
        if ((s[i].flags & 3) != 2)
            goto increment;
        {
            SoundStream *gg;
            s[i].byte_12 = 0;
            found = i;
            gg = sound_streams;
            p = (SoundStream *)((i * sizeof(SoundStream)) + (unsigned int)gg);
        }
        goto claim;
    }
    claim:
        p->flags |= 1;
    }
out:
    return found;
}
