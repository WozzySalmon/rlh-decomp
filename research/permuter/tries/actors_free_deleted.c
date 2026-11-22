/* actors_free_deleted: decomp-permuter's try (2026-11-22): 16 words differ from the original's, where src/actors_free_deleted.c has 23.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actors_free_deleted(void)
{
  struct 
  {
    Pool *pool;
    Actor **cursor;
  } it;
  Actor **cur;
  it.pool = &actor_pool;
  it.cursor = (Actor **) (*((void ***) (((char *) (&actor_pool)) + 0x18)));
  while (it.cursor < (((Actor **) (*((void ***) (((char *) it.pool) + 0x18)))) + (*actor_list_count)))
  {
    Actor **p;
    Actor **next;
    Actor *a;
    if (p)
    {
      p = it.cursor;
      a = *p;
    }
    else
    {
      p = it.cursor;
      a = *p;
    }
    if (a->owner)
    {
      if (a->owner->flags & 1)
      {
        a->owner = 0;
      }
    }
    next = p + 1;
    it.cursor = next;
  }

  cur = ((Actor **) (*((void ***) (((char *) it.pool) + 0x18)))) + (*actor_list_count);
  it.cursor = cur;
  goto test;
  do
  {
    do
    {
      Actor *a = cur[-1];
      it.cursor = cur - 1;
      if (a->flags & 1)
      {
        if (!(a->flags & 0x800))
        {
          if (a->flags2 & 0x20)
          {
            actor_free(a);
          }
          else
          {
            a->flags2 |= 0x20;
          }
        }
      }
      cur = it.cursor;
      test:
      ;

      ;
    }
    while (cur > ((Actor **) (*((void ***) (((char *) it.pool) + 0x18)))));
  }
  while (cur > ((Actor **) (*((void ***) (((char *) it.pool) + 0x18)))));
}
