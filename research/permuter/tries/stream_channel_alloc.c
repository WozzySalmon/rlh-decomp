/* stream_channel_alloc: decomp-permuter's try (2026-11-15): 59 words differ from the original's, where src/stream_channel_alloc.c has 60.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int stream_channel_alloc(int prefer_kind2)
{
  unsigned int i;
  unsigned int n;
  if (!(sound_system.flags & 1))
  {
    return -4;
  }
  n = sound_system.stream_count;
  for (i = 0; i < n; i++)
  {
    SoundStream *s = &sound_streams[i];
    n = 7;
    if ((prefer_kind2) ? ((s->flags & 3) == 2) : ((s->flags & n) == 0))
    {
      s->byte_12 = 0;
 do { sound_streams[i].flags |= 1; } while (0);
      return i;
    }
  }

  return -1;
}
