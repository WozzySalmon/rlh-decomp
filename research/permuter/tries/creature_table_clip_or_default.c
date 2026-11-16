/* creature_table_clip_or_default: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/creature_table_clip_or_default.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
