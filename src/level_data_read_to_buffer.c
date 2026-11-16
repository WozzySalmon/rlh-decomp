/* level_data_read_to_buffer 0x1ea0e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Reads size bytes of the level data file from the current offset
 * through the stream buffer (stream_read_range_request returns the buffer; _wait waits for it), copies them to dst and advances the offset
 * (verified; the first call's argument is the file as passed in). */
#include "level_data.h"

void level_data_read_to_buffer(const char *name, void *dst, int size)
{
    char *buffer;

    stream_file_size_lookup(name);
    buffer = stream_read_range_request(name, level_data_offset, size, level_data_read_done);
    stream_read_range_wait();
    memcpy(dst, buffer, size);
    level_data_offset += size;
}
