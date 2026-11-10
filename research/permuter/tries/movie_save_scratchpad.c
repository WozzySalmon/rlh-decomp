/* movie_save_scratchpad: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/movie_save_scratchpad.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void movie_save_scratchpad(void)
{
  char *src;
  char *dst;
  int i;
  src = (char *) 0x70000000;
  FlushCache(0);
  dst = movie_scratchpad_copy;
  for (i = 0x3fff; i >= 0; i--)
  {
    *(dst++) = *(src++);
  }

  FlushCache(0);
}
