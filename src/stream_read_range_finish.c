/* stream_read_range_finish 0x1d9318: if a stream read is in flight, clears it, flushes the data cache over the buffer and calls the stored completion callback. */
#include "stream.h"

void stream_read_range_finish(void)
{
    if (stream_read.active) {
        stream_read.active = 0;
        stream_read.unknown_04 = 0;
        SyncDCache(stream_read.buffer, stream_read.buffer + stream_read_length);
        stream_read.done(stream_read.done_arg1, stream_read.done_arg2);
        stream_read.done_arg1 = 0;
    }
}
