/* vermin_state_dying: decomp-permuter's try (2026-11-13): 13 words differ from the original's, where src/vermin_state_dying.c has 47.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void vermin_state_dying(Actor *actor)
{
  char *record = ((char *) actor) + 0x168;
  int *new_var;
  int index;
  if (((*((float *) (record + 0x20))) <= 0.0f) || (actor->update == vermin_state_dive))
  {
    vermin_explode(1.5f, actor, *new_var);
  }
  index = vermin_group_find(*((Actor **) (record + 0x24)));
  if (index != 4)
  {
    VerminGroup *group = &vermin_groups[index];
    int alive = 0;
    Actor **slot = &group->slots[0].actor;
    int i;
    for (i = 0; i < 2; i++, slot += 2)
    {
      new_var = (int *) (record + 0x18);
      if ((*slot) == actor)
      {
        *slot = 0;
        group->count--;
      }
      else
        if ((*slot) != 0)
      {
        alive++;
      }
    }

    if (alive == 0)
    {
      group->count = 0;
      group->owner = 0;
    }
  }
}
