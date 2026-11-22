/* movie_threads_start: decomp-permuter's try (2026-11-22): 4 words differ from the original's, where src/movie_threads_start.c has 6.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void movie_threads_start(const char *name)
{
  ThreadParam param;
  int thread;
  void *entry;
  movie_vsync_enabled = 0;
  movie_vsync_count = 0;
  movie_frame_release_pending = 0;
  movie_vsync_word_d4 = 0;
  movie_vsync_word_d8 = 0;
  *((volatile unsigned int *) 0x1000e000) |= 3;
  *((volatile unsigned int *) 0x1000e010) = 4;
  ring_buffer_init(movie_ring);
  sceMpegInit();
  movie_mpeg_init(&movie_mpeg_state, movie_mpeg_buffer, 0x13c768, movie_bitstream_buffer, movie_mpeg_work, 256, movie_mpeg_work2, 512);
  stream_thread_init(&movie_audio_stream, movie_audio_ring_data, 0xc000, 24576);
  movie_mpeg_create_decoder(&movie_mpeg_state, 0, 0, movie_video_put, movie_ring);
  if (movie_has_audio)
  {
    movie_mpeg_create_decoder(&movie_mpeg_state, 2, 0, movie_ring_write, movie_ring);
  }
  movie_frame_queue_init(&movie_frame_queue, (char *) ((movie_frame_images & 0x0fffffff) | 0x20000000), (MovieFrameRecord *) movie_frame_records, 2);
  param.stack = (void *) movie_idle_stack;
  entry = movie_idle_thread_entry;
  param.entry = entry;
  param.stack_size = 2048;
  param.init_priority = 1;
  param.gp = game_gp;
  movie_frame_images++;
  movie_frame_images--;
  param.option = 0;
  thread = CreateThread(&param);
  movie_idle_thread = thread;
  _StartThread(thread, 0);
  param.entry = movie_decode_thread_entry;
  param.stack = (void *) movie_decode_stack;
  param.stack_size = 16384;
  param.init_priority = 1;
  param.gp = game_gp;
  param.option = 0;
  thread = CreateThread(&param);
  movie_decode_thread = thread;
  _StartThread(thread, &movie_mpeg_state);
  while (movie_open_file(&movie_file, name) == 0)
  {
    ;
  }

  movie_mpeg_state.intc_handler_id = AddIntcHandler(2, (int (*)(int)) movie_vsync_handler, 0);
  EnableIntc(2);
  movie_mpeg_state.dmac_handler_id = AddDmacHandler(2, (int (*)(int)) movie_vblank_end_handler, 0);
  EnableDmac(2);
}
