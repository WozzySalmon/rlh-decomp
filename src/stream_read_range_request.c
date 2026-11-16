/* stream_read_range_request 0x1d92e0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Starts an asynchronous read of `size` bytes at `offset` of file `name` into the stream buffer, when the size
 * fits in stream_read_length bytes: stores the completion callback and returns where the data will be
 * (stream_read_range_start's result). Returns 0 when the size is too large (verified from the words; roles
 * inferred). */
#include "stream.h"

OWN(0x410750, int stream_read_length);   /* stream.h names it; the original reaches it gp-relative (this file's small data) */

char *stream_read_range_request(const char *name, int offset, int size, void (*done)(int arg1, int arg2))
{
    if ((unsigned int)size > stream_read_length)
        return 0;
    stream_read.done = done;
    return stream_read_range_start(name, offset, size);
}
