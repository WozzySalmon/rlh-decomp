/* script_get_actor: decomp-permuter's try (2026-11-16): 11 words differ from the original's, where src/script_get_actor.c has 13.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int script_get_actor(int decl_index, Actor **actor)
{
  unsigned int new_var;
  unsigned int *new_var2;
  if (decl_index != (-1))
  {
    *actor = actor_by_decl_index(decl_index);
  }
  if (!(*actor))
  {
    return 1;
  }
  new_var2 = &new_var;
  if ((*((short *) (((char *) (*actor)) + 0x26c))) <= (new_var = 0))
  {
    return 1;
  }
  if ((*actor)->flags & 1)
  {
    return 1;
  }
  return *new_var2;
}
