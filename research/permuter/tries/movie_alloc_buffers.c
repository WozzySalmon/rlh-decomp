/* movie_alloc_buffers: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/movie_alloc_buffers.c has 20.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void movie_alloc_buffers(int mode)
{
  long *new_var;
  long p;
  long q;
  long t;
  RwResourcesEmptyArena();
  if (RwResourcesAllocateResEntry(movie_res_entry, &movie_res_entry, 0x447000, 0) == 0)
  {
    view_start_frame(1);
    debug_print_at(10, 10, "%s", "PlayMovie Error: RW Arena failed allocation");
    brightness_apply(1, 1);
  }
  p = ((long) movie_res_entry) + 24;
  if (1)
  {
    new_var = &q;
    memset((void *) p, 0, 0x447000);
    asm volatile("" : : : "memory");
    p = (p + 63) & (-64);
    movie_frame_images = p;
    t = p + 0x32a000;
    p = (t + 63) & (-64);
    movie_frame_records = p;
    q = p + 0x99c80;
    q = (*new_var) + 63;
    p = (*new_var) & (-64);
    movie_mpeg_work = p;
    q = p + 4112;
    p = ((*new_var) + 63) & (-64);
    movie_idle_stack = p;
    q = p + 2048;
    p = ((*new_var) + 63) & (-64);
    movie_audio_ring_data = p;
    q = p + 0xc000;
    p = 63;
    p = ((*new_var) + p) & (-64);
    movie_decode_stack = p;
    q = p + 0x4000;
    p = ((*new_var) + 63) & (-64);
    movie_mpeg_work2 = p;
    p = 0;
  }
  mem_layer_push(1, p);
  movie_mpeg_buffer = mem_alloc_tracked(0x13c768);
  movie_ring = mem_alloc_tracked(0x5000c);
  movie_bitstream_buffer = mem_alloc_tracked(0x80000);
  mem_layer_pop(1);
}
