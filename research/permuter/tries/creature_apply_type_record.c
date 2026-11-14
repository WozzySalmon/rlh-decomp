/* creature_apply_type_record: decomp-permuter's try (2026-11-14): 13 words differ from the original's, where src/creature_apply_type_record.c has 26.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void creature_apply_type_record(Creature *creature, char *record, void *data)
{
  ActorArmor *a = creature->armor;
  int new_var3;
  char *new_var2;
  char *new_var;
  char *new_var4;
  unsigned short new_var5;
  a->field_04 = *((float *) (((char *) record) + 0x04));
  a->field_2c = *((unsigned short *) (((char *) record) + 0x2c));
  a->field_08 = *((float *) (((char *) record) + 0x08));
  new_var5 = *((unsigned short *) (((char *) record) + 0x24));
  a->field_18 = *((int *) (((char *) record) + 0x18));
  a->field_10 = *((float *) (((char *) record) + 0x10));
  a->field_24 = new_var5;
  a->field_30 = *((float *) (((char *) record) + 0x30));
  new_var2 = ((char *) data) + 0x1c;
  do
  {
    a->field_28 = *((float *) (0x28 + ((char *) record)));
    new_var4 = (char *) data;
    a->max_health = *((unsigned short *) (new_var4 + 0x18));
  }
  while (0);
  a->field_14 = *((int *) (new_var4 + 0x2c));
  a->armor = *((unsigned short *) new_var2);
  new_var3 = *((int *) (new_var4 + 0x30));
  a->field_20 = *((float *) (0x20 + new_var4));
  a->field_1c = new_var3;
  new_var = new_var4;
  creature->health = *((unsigned short *) (new_var + 0x14));
}
