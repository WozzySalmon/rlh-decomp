/* stream_channel_alloc 0x15c328: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is one
 * loop over the streams, and the claimed stream's address is the index's offset plus the table).
 * Claims a stream (sets bit 0 of its flags): the first free one, or with a nonzero argument the first whose flags &
 * 3 == 2; returns its index, -1 none, -4 sound not initialised. */
#include "sound.h"

int stream_channel_alloc(int prefer_kind2)
{
    int found = -1;
    int i;
    SoundStream *claimed;

    if (!(sound_system.flags & 1))
        return -4;
    for (i = 0; i < sound_system.stream_count; i++) {
        if (prefer_kind2) {
            if ((sound_streams[i].flags & 3) == 2) {
                sound_streams[i].byte_12 = 0;
                found = i;
                claimed = (SoundStream *)(i * sizeof(SoundStream) + (int)sound_streams);   /* index first: the original's add */
                claimed->flags |= 1;
                break;
            }
        } else {
            if ((sound_streams[i].flags & 7) == 0) {
                sound_streams[i].byte_12 = 0;
                found = i;
                claimed = (SoundStream *)(i * sizeof(SoundStream) + (int)sound_streams);   /* index first: the original's add */
                claimed->flags |= 1;
                break;
            }
        }
    }
    return found;
}
