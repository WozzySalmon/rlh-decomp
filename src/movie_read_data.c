/* movie_read_data 0x159570: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Reads up to `size` bytes of the movie file into `buffer`: from the CD stream in 2 KB sectors (size >> 11 of them;
 * returns the sectors read << 11) or from the host file; returns the byte count (verified: disassembly). */
#include "movie.h"
#include "file.h"

int movie_read_data(MovieFile *file, void *buffer, int size)
{
    int error;

    if (file->on_cd)
        return sceCdStRead(size >> 11, buffer, 1, &error) << 11;
    return sceRead(file->fd, buffer, size);
}
