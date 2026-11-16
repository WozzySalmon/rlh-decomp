/* movie_alloc_buffers 0x1581a8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, from the
 * permuter's try: the carve steps read through a pointer to q, and the empty asm after the memset).
 * Empties RenderWare's resource arena and takes one 0x447000-byte entry (verified); when that fails, shows
 * "PlayMovie Error: RW Arena failed allocation" and goes on (verified). Clears the entry, then carves it into
 * the movie's frame images, frame records and work areas, each piece 64-aligned, kept in the movie.h globals;
 * then allocates three tracked blocks on memory layer 1 (verified). The caller passes its mode in a0; unused
 * here (verified).
 * Matching tricks, for the clean-up pass (each one tested 2026-11-16: without it, no match):
 * - `step` points at q, and each step's length is read back through it: this gives the original's registers
 *   (plain q: 28 words differ).
 * - t is the first step's temporary, on its own: the original makes that add in the constant's register.
 * - The empty asm after the memset is a compiler barrier. It writes no instruction; it keeps the carving after
 *   the call, in the original's order (at the end of the function instead: 29 words differ). */
#include "movie.h"
#include "system.h"
#include "mem.h"

OWN(0x40f9e8, void *movie_res_entry);

void movie_alloc_buffers(int mode)
{
    long *step;  /* points at q: each carve step reads its length through it (the permuter's form) */
    long p;
    long q;      /* a carve step's length added to the running value */
    long t;      /* the first step's, on its own: the original makes that add in the constant's register */

    RwResourcesEmptyArena();
    if (RwResourcesAllocateResEntry(movie_res_entry, &movie_res_entry, 0x447000, 0) == 0) {
        view_start_frame(1);
        debug_print_at(10, 10, "%s", "PlayMovie Error: RW Arena failed allocation");
        brightness_apply(1, 1);
    }
    p = (long)movie_res_entry + 24;
    step = &q;
    memset((void *)p, 0, 0x447000);
    asm volatile("" ::: "memory");
    p = (p + 63) & -64;
    movie_frame_images = p;
    t = p + 0x32a000;
    p = (t + 63) & -64;
    movie_frame_records = p;
    q = p + 0x99c80;
    q = *step + 63;
    p = *step & -64;
    movie_mpeg_work = p;
    q = p + 4112;
    p = (*step + 63) & -64;
    movie_idle_stack = p;
    q = p + 2048;
    p = (*step + 63) & -64;
    movie_audio_ring_data = p;
    q = p + 0xc000;
    p = (*step + 63) & -64;
    movie_decode_stack = p;
    q = p + 0x4000;
    p = (*step + 63) & -64;
    movie_mpeg_work2 = p;
    mem_layer_push(1, 0);
    movie_mpeg_buffer = mem_alloc_tracked(0x13c768);
    movie_ring = mem_alloc_tracked(0x5000c);
    movie_bitstream_buffer = mem_alloc_tracked(0x80000);
    mem_layer_pop(1);
}
