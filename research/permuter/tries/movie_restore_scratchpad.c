/* movie_restore_scratchpad: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/movie_restore_scratchpad.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
volatile unsigned long long movie_restore_scratchpad(void)
{
  int new_var;
  char *src;
  char *dst;
  char *new_var2;
  int i;
  dst = (char *) 0x70000000;
  FlushCache(0);
  new_var = 0;
  src = movie_scratchpad_copy;
  for (i = 0x3fff; i >= new_var; i--)
  {
    *(dst++) = *(new_var2 = &(*(src++)));
  }

  FlushCache(0);
}
