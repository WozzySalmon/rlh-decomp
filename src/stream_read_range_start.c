/* stream_read_range_start 0x1d9200: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Finds the file `name` on the disc (its search record is kept, and the search is skipped when the same path was
 * searched last), starts the sound stream's read of the sectors that hold `size` bytes at `offset` into the stream
 * buffer, and returns where the byte at `offset` will be in the buffer. The completion callback's two arguments
 * are set to that address and `size` (verified from the words; the roles are inferred). */
#include "stream.h"
#include "system.h"
#include "sound.h"
#include "movie.h"

char *stream_read_range_start(const char *name, unsigned int offset, unsigned int size)
{
    char unused[48];   /* dead (open): the original's frame has 48 bytes below the path */
    char path[128];
    char *data;

    printf("streaming data\n");
    stream_file_path_build(path, name);
    if (strcmp(stream_read.file_name, path) != 0) {
        strcpy(stream_read.file_name, path);
        sceCdSearchFile(&stream_read.file_sector, path);
    }
    stream_read.stream_index = sound_stream_open(stream_read.file_sector + (offset >> 11), (size >> 11) + 2, (unsigned int)stream_read.buffer);
    data = stream_read.buffer + (offset & 0x7ff);
    stream_read.done_arg2 = size;
    stream_read.done_arg1 = (int)data;
    return data;
}
