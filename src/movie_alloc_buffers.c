/* movie_alloc_buffers 0x1581a8: UNCHECKED (match_check.py: NO MATCH, 57 words differ, ours 104 words, original 105; register choice and scheduling in the carving arithmetic: the original keeps the running value in t0 and the 64-byte mask in a1 and delays the stores, ours picks t1/a3 and stores early).
 * Empties RenderWare's resource arena and takes one 0x447000-byte entry (verified); when that fails, shows
 * "PlayMovie Error: RW Arena failed allocation" and goes on (verified). Clears the entry, then carves it (each
 * piece 64-aligned) into the movie's frame images, frame records and work areas, kept in the movie.h globals;
 * then allocates three tracked blocks on memory layer 1 (verified). The caller passes its mode in a0; unused here
 * (verified). */
#include "movie.h"
#include "system.h"
#include "mem.h"

OWN(0x40f9e8, void *movie_res_entry);

void movie_alloc_buffers(int mode)
{
    long p;

    RwResourcesEmptyArena();
    if (RwResourcesAllocateResEntry(movie_res_entry, &movie_res_entry, 0x447000, 0) == 0) {
        view_start_frame(1);
        debug_print_at(10, 10, "%s", "PlayMovie Error: RW Arena failed allocation");
        brightness_apply(1, 1);
    }
    p = (long)movie_res_entry + 24;
    memset((void *)p, 0, 0x447000);
    p = (p + 63) & -64;
    movie_frame_images = p;
    p = p + 0x32a000;
    p = (p + 63) & -64;
    movie_frame_records = p;
    p = p + 0x99c80;
    p = (p + 63) & -64;
    movie_mpeg_work = p;
    p = p + 4112;
    p = (p + 63) & -64;
    movie_idle_stack = p;
    p = p + 2048;
    p = (p + 63) & -64;
    movie_audio_ring_data = p;
    p = p + 0xc000;
    p = (p + 63) & -64;
    movie_decode_stack = p;
    p = p + 0x4000;
    p = (p + 63) & -64;
    movie_mpeg_work2 = p;
    mem_layer_push(1, 0);
    movie_mpeg_buffer = mem_alloc_tracked(0x13c768);
    movie_ring = mem_alloc_tracked(0x5000c);
    movie_bitstream_buffer = mem_alloc_tracked(0x80000);
    mem_layer_pop(1);
}
