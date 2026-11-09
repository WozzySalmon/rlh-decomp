/* movie_free_buffers 0x158350: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees what movie_alloc_buffers took: the RenderWare arena entry (a gp-relative word of this file), then the three
 * tracked blocks (the MPEG buffer, the file ring and the bitstream buffer), the last as a tail call (verified). The caller passes its mode in a0; the function ignores it (verified). */
#include "movie.h"
#include "save.h"

OWN(0x40f9e8, void *movie_res_entry);

void movie_free_buffers(int mode)
{
    RwResourcesFreeResEntry(movie_res_entry);
    mem_free_tracked(movie_mpeg_buffer);
    mem_free_tracked(movie_ring);
    mem_free_tracked(movie_bitstream_buffer);
}
