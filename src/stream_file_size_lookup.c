/* stream_file_size_lookup 0x1d93e0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Looks the file `name` up on the disc and returns its size in bytes. The search is skipped when the same path was
 * searched last; the record is kept in stream_read (verified from the words; the roles are inferred). */
#include "stream.h"
#include "system.h"
#include "movie.h"

int stream_file_size_lookup(const char *name)
{
    char path[128];

    stream_file_path_build(path, name);
    if (strcmp(stream_read.file_name, path) != 0) {
        strcpy(stream_read.file_name, path);
        sceCdSearchFile(&stream_read.file_sector, path);
    }
    return stream_read.file_bytes;
}
