/* collision_body_list: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/collision_body_list.c had 3 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int *collision_body_list(void)
{
  int new_var;
  new_var = 0x20;
  return &(*((int *) (((char *) (&body_pool)) + new_var)));
}
