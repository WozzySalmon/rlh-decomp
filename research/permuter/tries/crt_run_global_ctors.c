/* crt_run_global_ctors: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/crt_run_global_ctors.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void crt_run_global_ctors(void)
{
  long count = global_ctor_table[0];
  int i;
  long new_var;
  if (count == (-1))
  {
    for (count = 0; global_ctor_table[(int) (count + 1)]; count++)
    {
      ;
    }

  }
  new_var = count;
 do { for (i = (int) new_var; i != 0; i--) { ((void (*)(void)) global_ctor_table[i])(); } } while (0);
}
