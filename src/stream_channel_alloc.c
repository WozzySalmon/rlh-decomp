/* stream_channel_alloc 0x15c328: claims a stream (sets bit 0 of its flags): the first free one, or with a nonzero
 * argument the first whose flags & 3 == 2; returns its index, -1 none, -4 sound not initialised. */
#include "sound.h"

int stream_channel_alloc(int prefer_kind2)
{
    unsigned int i, n;

    if (!(sound_system.flags & 1))
        return -4;
    n = sound_system.stream_count;
    for (i = 0; i < n; i++) {
        SoundStream *s = &sound_streams[i];

        if (prefer_kind2 ? (s->flags & 3) == 2 : (s->flags & 7) == 0) {
            s->byte_12 = 0;
            sound_streams[i].flags |= 1;
            return i;
        }
    }
    return -1;
}
