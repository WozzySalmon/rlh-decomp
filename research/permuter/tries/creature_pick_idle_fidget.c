/* creature_pick_idle_fidget: decomp-permuter's try (2026-11-14): 1 words differ from the original's, where src/creature_pick_idle_fidget.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int creature_pick_idle_fidget(Creature *creature, AttackRow *table)
{
  AttackRecord *record;
  char new_var;
  if (cinematic_mode_get() != 0)
  {
    return 0;
  }
  if (rand_int_range(0, 100) <= 80)
  {
    return 0;
  }
  record = creature_pick_attack(creature->type, table, creature->anim->group);
  new_var = (record) ? (record->clip) : (0);
  return new_var;
}
