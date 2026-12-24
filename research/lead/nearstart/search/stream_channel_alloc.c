/* stream_channel_alloc 0x15c328: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 60 words, original 60;
 * the claim pointer's registers and the peel's kind constant still differ: loading the stream table into the claim
 * pointer and then stepping it by i comes closest in plain C (adding i * the stride to an unsigned copy of the
 * pointer gave 3, as a pointer passed through an integer)).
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
            DEBUG_STUB();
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
            s[i].byte_12 = 0;
            found = i;
            p = sound_streams;
            p += i;
            goto claim;
        }
    increment:
        do {
        i++;
        if (i >= sound_system.stream_count)
            goto out;
        if (!prefer_kind2)
            goto free_body;
        } while (0);
        if ((s[i].flags & 3) != 2)
            goto increment;
        {
            s[i].byte_12 = 0;
            found = i;
            p = sound_streams;
            p += i;
        }
        goto claim;
    }
    claim:
        p->flags |= 1;
    }
out:
    return found;
}
