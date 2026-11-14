/* rand_int_range: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/rand_int_range.c had 1 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int rand_int_range(int lo, int hi)
{
  long long span = hi - lo;
  return ((int) (((unsigned long long) ((span * rand()) + (0x7fffffff / 2))) / 0x7fffffff)) + lo;
}
