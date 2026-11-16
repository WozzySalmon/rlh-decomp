/* stream_read_range_finish 0x1d9318: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * stream_read_length is declared OWN: the original reads it gp-relative, as this file's own small data).
 * If a stream read is in flight, clears it, flushes the data cache over the buffer and calls the stored completion
 * callback. */
#include "stream.h"

OWN(0x410750, int stream_read_length);   /* stream.h names it; the original reaches it gp-relative (it is this file's small data) */

void stream_read_range_finish(void)
{
    if (stream_read.active) {
        stream_read.active = 0;
        stream_read.stream_index = 0;
        SyncDCache(stream_read.buffer, stream_read.buffer + stream_read_length);
        stream_read.done(stream_read.done_arg1, stream_read.done_arg2);
        stream_read.done_arg1 = 0;
    }
}
