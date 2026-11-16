/* scratchpad_restore_from_ram: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/scratchpad_restore_from_ram.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void scratchpad_restore_from_ram(void)
{
  char *src;
  char *dst;
  int i;
  dst = (char *) 0x70000000;
  FlushCache(0);
  src = scratchpad_ram_copy;
  for (i = 0x3fff; i >= 0; i--)
  {
    *(dst++) = *(src++);
  }

  FlushCache(0);
}
