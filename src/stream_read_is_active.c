/* stream_read_is_active 0x1d93d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Whether the stream read's word at +4 (unknown_04 in StreamRead; the note called it a handle) is above zero
 * (verified from the words; the role is inferred). */
#include "stream.h"
#include "save.h"

int stream_read_is_active(void)
{
    return stream_read.unknown_04 > 0;
}
