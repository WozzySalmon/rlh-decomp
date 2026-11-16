/* rand_index: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/rand_index.c has 19.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int rand_index(int count)
{
  long long new_var;
  new_var = (long long) count;
  return (int) ((((unsigned long long) (new_var * rand())) + 0x3fffffff) / 0x7fffffff);
}
