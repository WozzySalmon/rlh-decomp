/* actors_delete_level: decomp-permuter's try (2026-11-16): 36 words differ from the original's, where src/actors_delete_level.c has 45.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actors_delete_level(void)
{
  void ***new_var;
  char *new_var3;
  int new_var2;
  Pool *new_var4;
  Actor **p;
  new_var2 = 0x18;
  new_var3 = (char *) (&actor_pool);
  new_var = (void ***) (new_var3 + new_var2);
  new_var4 = &actor_pool;
  while (((Actor **) (*((void ***) (((char *) new_var4) + new_var2)))) < ((*new_var) + (*actor_list_count)))
  {
    Actor *a = *(*((void ***) (new_var3 + new_var2)));
    if (((*((short *) (((char *) a) + 0x26c))) <= 0) && (!(a->flags & 0x1000001)))
    {
      if (new_var2)
      {
        actor_delete(a);
      }
      else
      {
        actor_delete(a);
      }
    }
    p++;
  }

}
