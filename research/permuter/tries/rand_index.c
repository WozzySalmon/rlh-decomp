/* rand_index: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/rand_index.c had 19 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int rand_index(int count)
{
  long long new_var;
  new_var = (long long) count;
  return (int) ((((unsigned long long) (new_var * rand())) + 0x3fffffff) / 0x7fffffff);
}
