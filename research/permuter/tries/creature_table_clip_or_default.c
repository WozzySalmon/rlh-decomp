/* creature_table_clip_or_default: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/creature_table_clip_or_default.c had 3 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int creature_table_clip_or_default(Creature *creature, AttackRow *table, int default_clip)
{
  AttackRecord *record = creature_pick_attack(creature->type, table, creature->anim->group);
  if (record)
  {
    return (record) ? (record->clip) : (default_clip);
  }
  else
  {
    return (record) ? (record->clip) : (default_clip);
  }
}
