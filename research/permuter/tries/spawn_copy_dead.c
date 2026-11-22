/* spawn_copy_dead: decomp-permuter's try (2026-11-22): 4 words differ from the original's, where src/spawn_copy_dead.c has 6.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int spawn_copy_dead(SpawnSlot *slot, int health_counts)
{
  Actor *actor = slot->actor;
  int hidden;
  int dead;
  if (((int) actor) > 0)
  {
    goto live;
  }
  dead:
  return 1;

  live:
  if ((*((int *) (((char *) actor) + 0x28))) != slot->serial)
  {
    goto dead;
  }

  if (dead)
  {
    hidden = actor->flags;
    hidden &= 1;
    dead = 1;
  }
  else
  {
    hidden = actor->flags;
    hidden &= 1;
    dead = 1;
  }
  if (!hidden)
  {
    if (health_counts)
    {
      dead = !(hidden < (*((short *) (((char *) actor) + 0x26c))));
    }
    else
    {
      dead = 0;
    }
  }
  return dead;
}
