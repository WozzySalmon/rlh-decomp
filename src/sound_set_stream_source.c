/* sound_set_stream_source 0x160cc0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stores the source used for sound streaming in this file's word (verified: disassembly; what it points to
 * is open): -2 if null, else 0. */
#include "sound.h"

OWN(0x40fb08, void *sound_stream_source);

int sound_set_stream_source(void *source)
{
    if (source == 0)
        return -2;
    sound_stream_source = source;
    return 0;
}
