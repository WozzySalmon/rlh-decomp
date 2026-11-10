/* scratchpad_restore_from_ram: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/scratchpad_restore_from_ram.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
