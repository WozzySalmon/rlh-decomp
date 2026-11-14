/* actors_delete_level: decomp-permuter's try (2026-11-13): 40 words differ from the original's, where src/actors_delete_level.c has 45.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actors_delete_level(void)
{
  Actor **p;
  while (((Actor **) (*((void ***) (((char *) (&actor_pool)) + 0x18)))) < (((Actor **) (*((void ***) (((char *) (&actor_pool)) + 0x18)))) + (*actor_list_count)))
  {
    Actor *a = *((Actor **) (*((void ***) (((char *) (&actor_pool)) + 0x18))));
    if (((*((short *) (((char *) a) + 0x26c))) <= 0) && (!(a->flags & 0x1000001)))
    {
      actor_delete(a);
    }
    p++;
  }

}
