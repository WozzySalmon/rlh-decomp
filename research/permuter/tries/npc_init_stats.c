/* npc_init_stats: decomp-permuter's try (2026-11-16): 10 words differ from the original's, where src/npc_init_stats.c has 20.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void npc_init_stats(Actor *actor, char *type_record, char *spawn_record)
{
  NpcStats *s = ((Npc *) actor)->stats;
  int new_var;
  int new_var2;
  s->walk_speed = *((float *) (type_record + 0x04));
  s->field_18 = *((int *) (type_record + 0x18));
  s->run_speed = *((float *) (type_record + 0x08));
  new_var = *((int *) (spawn_record + 0x2c));
  do
  {
    s->turn_rate = *((float *) (type_record + 0x10));
  }
  while (0);
  s->near_range = (new_var2 = new_var);
  s->start_health = *((unsigned short *) (spawn_record + 0x18));
  s->field_02 = (new_var2 = *((unsigned short *) (spawn_record + 0x1c)));
  s->field_20 = *((float *) (spawn_record + 0x20));
  s->far_range = *((int *) (spawn_record - -0x30));
  *((unsigned short *) (((char *) actor) + 0x26c)) = *((unsigned short *) (spawn_record + 0x14));
}
