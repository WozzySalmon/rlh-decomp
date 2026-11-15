/* creature_pick_idle_fidget: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/creature_pick_idle_fidget.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int creature_pick_idle_fidget(Creature *creature, AttackRow *table)
{
  int new_var3;
  AttackRecord *record;
  int new_var;
  char *new_var2;
  new_var3 = cinematic_mode_get() != 0;
  if (new_var3)
  {
    return 0;
  }
  if (rand_int_range(0, 100) <= 80)
  {
    return 0;
  }
  record = creature_pick_attack(creature->type, table, creature->anim->group);
  new_var = (record) ? (record->clip) : (0);
  ;
  return *(&new_var);
}
