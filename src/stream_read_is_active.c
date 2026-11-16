/* stream_read_is_active 0x1d93d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Whether a stream read is in flight: the sound stream it is on (+4, StreamRead.stream_index) is above zero
 * (verified from the words; the index comes from sound_stream_open). */
#include "stream.h"
#include "save.h"

int stream_read_is_active(void)
{
    return stream_read.stream_index > 0;
}
