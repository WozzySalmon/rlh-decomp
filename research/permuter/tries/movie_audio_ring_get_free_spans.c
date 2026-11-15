/* movie_audio_ring_get_free_spans: decomp-permuter's try (2026-11-15): 7 words differ from the original's, where src/movie_audio_ring_get_free_spans.c has 13.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void movie_audio_ring_get_free_spans(MovieAudio *m, int *p1, int *n1, int *p2, int *n2)
{
  int new_var;
  int new_var3;
  int fill;
  int write_pos;
  int *new_var2;
  MovieAudio *new_var4;
  int avail;
  int to_end;
  int ring;
  if (m->state == 0)
  {
    fill = m->prefix_fill;
    *n1 = 40 - fill;
    new_var4 = m;
    *p1 = ((int) new_var4) + ((int) (fill + 4));
    to_end = new_var4->ring_data;
    *n2 = m->ring_size;
    *p2 = to_end;
  }
  else
  {
    new_var3 = new_var4->bytes_written;
    ring = m->ring_data;
    avail = m->ring_size - new_var3;
    write_pos = m->write_pos;
    to_end = m->ring_size - write_pos;
    if (avail <= to_end)
    {
      *n1 = avail;
      *n2 = 0;
      *p1 = ring + write_pos;
      *p2 = 0;
    }
    else
    {
      new_var2 = n1;
      *new_var2 = to_end;
      avail = avail;
      *p1 = ring + write_pos;
      new_var = avail - (m->ring_size - new_var4->write_pos);
      *p2 = m->ring_data;
      *n2 = new_var;
    }
  }
}
