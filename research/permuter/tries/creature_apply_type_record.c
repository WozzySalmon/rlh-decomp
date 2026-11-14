/* creature_apply_type_record: decomp-permuter's try (2026-11-13): 16 words differ from the original's, where src/creature_apply_type_record.c has 26.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void creature_apply_type_record(Creature *creature, char *record, void *data)
{
  ActorArmor *a = creature->armor;
  a->field_04 = *((float *) (((char *) record) + 0x04));
  a->field_2c = *((unsigned short *) (((char *) record) + 0x2c));
  a->field_08 = *((float *) (((char *) record) + 0x08));
  a->field_18 = *((int *) (((char *) record) + 0x18));
  a->field_10 = *((float *) (((char *) record) + 0x10));
  a->field_24 = *((unsigned short *) (((char *) record) + 0x24));
  a->field_30 = *((float *) (((char *) record) + 0x30));
 do { a->field_28 = *((float *) (((char *) record) + 0x28)); a->max_health = *((unsigned short *) (((char *) data) + 0x18)); } while (0);
  a->field_14 = *((int *) (((char *) data) + 0x2c));
  a->armor = *((unsigned short *) (((char *) data) + 0x1c));
  a->field_20 = *((float *) (0x20 + ((char *) data)));
  a->field_1c = *((int *) (((char *) data) + 0x30));
  creature->health = *((unsigned short *) (((char *) data) + 0x14));
}
