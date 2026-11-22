/* actor_attacked_by_type: decomp-permuter's try (2026-11-22): 1 words differ from the original's, where src/actor_attacked_by_type.c has 7.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int actor_attacked_by_type(Actor *actor, int type)
{
  struct 
  {
    Pool *pool;
    Actor **cursor;
  } it;
  Pool *p;
  void *answer;
  answer = 0;
  it.pool = &actor_pool;
  it.cursor = (Actor **) (*((void ***) (((char *) (&actor_pool)) + 0x18)));
  if ((it.cursor < (((Actor **) (*((void ***) (((char *) it.pool) + 0x18)))) + (*actor_list_count))) && (answer == 0))
  {
    do
    {
      Actor *target = *it.cursor;
      if (target->type == type)
      {
        actor_send_message(target, actor, 0x5b, (int) (&answer), 0);
      }
      it.cursor = (Actor **) (((char *) it.cursor) + 4);
      p = it.pool;
    }
    while ((it.cursor < (((Actor **) (*(((char *) p) + 0x18))) + (*actor_list_count))) && (answer == 0));
  }
  return (int) answer;
}
