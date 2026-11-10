/* movie_run_playback: decomp-permuter's try (2026-11-10): 2 words differ from the original's, where src/movie_run_playback.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int movie_run_playback(const char *name, int mode)
{
  MovieMpeg *mpeg;
  RingBuffer *ring;
  MovieFile *file;
 do { movie_threads_start(name); file = &movie_file; mpeg = &movie_mpeg_state; ring = movie_ring; movie_player_loop(mpeg, ring, file); movie_threads_shutdown(); } while (0);
  return movie_result;
 do { } while (0);
}
