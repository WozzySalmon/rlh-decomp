/* movie_alloc_buffers 0x1581a8: UNCHECKED (match_check.py: NO MATCH, 20 words differ, ours 105 words, original 105; only 20 words are not the original's (first at +0x98): the (int) conversions of the first two pieces take other registers (ours a2 and a0, original a3 and a2), the 0xc000 step's temporary sits in a3 where the original materialises the constant in a0 and adds in place, and the mem_layer_push argument setup is hoisted earlier (ours +0x124, original +0x134), which moves the last two stores: ours stores the mpeg work-2 word before the call with a `lui at`, the original in the call's delay slot, gp-relative).
 * Empties RenderWare's resource arena and takes one 0x447000-byte entry (verified); when that fails, shows
 * "PlayMovie Error: RW Arena failed allocation" and goes on (verified). Clears the entry, then carves it (each
 * piece 64-aligned; each step's length is added to a temporary of its own, which is what keeps the running
 * value in t0 and the 64-byte mask in a1 as the original has them, and the first step's temporary is a variable
 * of its own, which puts that add in the constant's register: verified from the words) into the movie's frame
 * images, frame records and work areas, kept in the movie.h globals; then allocates three tracked blocks on
 * memory layer 1 (verified). The caller passes its mode in a0; unused here (verified).
 * The trailing empty asm is a compiler barrier: without it GCC ends the function with a sibling call to
 * mem_layer_pop (j instead of jal and jr ra, 104 words); the original makes a plain call, so the barrier keeps
 * the call a call. It writes no instruction (verified: only the call's shape changes). */
#include "movie.h"
#include "system.h"
#include "mem.h"

OWN(0x40f9e8, void *movie_res_entry);

void movie_alloc_buffers(int mode)
{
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
    memset((void *)p, 0, 0x447000);
    p = (p + 63) & -64;
    movie_frame_images = p;
    t = p + 0x32a000;
    p = (t + 63) & -64;
    movie_frame_records = p;
    q = p + 0x99c80;
    p = (q + 63) & -64;
    movie_mpeg_work = p;
    q = p + 4112;
    p = (q + 63) & -64;
    movie_idle_stack = p;
    q = p + 2048;
    p = (q + 63) & -64;
    movie_audio_ring_data = p;
    q = p + 0xc000;
    p = (q + 63) & -64;
    movie_decode_stack = p;
    q = p + 0x4000;
    p = (q + 63) & -64;
    movie_mpeg_work2 = p;
    mem_layer_push(1, 0);
    movie_mpeg_buffer = mem_alloc_tracked(0x13c768);
    movie_ring = mem_alloc_tracked(0x5000c);
    movie_bitstream_buffer = mem_alloc_tracked(0x80000);
    mem_layer_pop(1);
    asm volatile("" ::: "memory");
}
