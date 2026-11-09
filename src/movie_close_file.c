/* movie_close_file 0x159520: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Closes the movie file: stops the CD stream and frees its IOP buffer when it is read from the disc, else closes the
 * host file; returns 1 (verified: disassembly). */
#include "movie.h"
#include "mem.h"
#include "file.h"
#include "movie_audio.h"

int movie_close_file(MovieFile *file)
{
    if (file->on_cd) {
        sceCdStStop();
        sceSifFreeIopHeap(file->iop_buffer);
    } else
        sceClose(file->fd);
    return 1;
}
