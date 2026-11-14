/* collision_body_list: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/collision_body_list.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int *collision_body_list(void)
{
  int new_var;
  new_var = 0x20;
  return &(*((int *) (((char *) (&body_pool)) + new_var)));
}
