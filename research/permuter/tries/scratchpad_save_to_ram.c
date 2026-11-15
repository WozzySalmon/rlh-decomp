/* scratchpad_save_to_ram: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/scratchpad_save_to_ram.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void scratchpad_save_to_ram(void)
{
  char *src;
  char *dst;
  int i;
  src = (char *) 0x70000000;
  FlushCache(0);
  dst = scratchpad_ram_copy;
  for (i = 0x3fff; i >= 0; i--)
  {
    *(dst++) = *(src++);
  }

  FlushCache(0);
}
