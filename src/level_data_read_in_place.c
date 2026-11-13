/* level_data_read_in_place 0x1ea168: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Reads size bytes of the level data file from the current offset through the stream
 * buffer (stream_read_range_request returns the buffer; _wait waits for it), advances the offset and returns the
 * buffer, without copying (verified: the words; the first call's argument is the file as passed in). */
#include "level_data.h"

char *level_data_read_in_place(const char *name, int size)
{
    char *buffer;

    stream_file_size_lookup(name);
    buffer = stream_read_range_request(name, level_data_offset, size, level_data_read_done);
    stream_read_range_wait();
    level_data_offset += size;
    return buffer;
}
