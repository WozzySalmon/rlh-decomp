/* rand_int_range: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/rand_int_range.c has 1.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int rand_int_range(int lo, int hi)
{
  long long span = hi - lo;
  return ((int) (((unsigned long long) ((span * rand()) + (0x7fffffff / 2))) / 0x7fffffff)) + lo;
}
