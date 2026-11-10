/* bfg_make_shot_gun: decomp-permuter's try (2026-11-10): 17 words differ from the original's, where src/bfg_make_shot_gun.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void bfg_make_shot_gun(Actor *actor)
{
  BfgData *d = (BfgData *) (((char *) actor) + 0x168);
  BfgGunCreate data;
  RwV3d pos;
  int new_var;
  BfgAlignedMatrix matrix;
  BfgAlignedMatrix *src;
  memset(&data, 0, sizeof(data));
  data.word_00 = 0;
  data.word_04 = -1;
  data.word_0c = 306;
  data.word_1c = 32;
  data.word_24 = 10;
  data.damage = d->shot_damage;
  data.word_30 = 0;
  data.word_34 = 100.0f;
  data.word_40 = 0.5f;
  data.word_44 = 1;
  data.word_48 = 1;
  data.fire_setting = 131;
  data.word_a0 = 309;
  data.word_a4 = 0;
  data.word_a8 = 472;
  data.word_ac = 389;
  data.word_b0 = 389;
  data.word_b4 = 389;
  data.word_b8 = 389;
  bfg_bone_position(&pos, actor, 2);
  if (actor->attach)
  {
    src = (BfgAlignedMatrix *) path_point_position(actor->attach);
  }
  else
  {
    src = (BfgAlignedMatrix *) (&actor->right);
  }
  matrix = *src;
  d->shot_gun = actor_create(12, 0, &pos, &matrix.matrix, &data, 0, 0);
  bfg_shot_record.model = 0;
  bfg_shot_record.word_31 = 0;
  bfg_shot_record.damage = d->shot_damage;
  bfg_shot_record.hit_type2 = 12;
  bfg_shot_record.damage2 = 1;
  bfg_shot_record.blast_radius = d->shot_radius;
  bfg_shot_record.blast_inner = d->shot_radius;
  bfg_shot_record.range = 150;
  bfg_shot_record.type = 131;
  bfg_shot_record.speed = d->shot_speed;
  new_var = 389;
  bfg_shot_record.word_01 = -1;
  bfg_shot_record.hit_type = 11;
  bfg_shot_record.word_32 = -1;
  bfg_shot_record.falloff = 0;
  bfg_shot_record.lifetime = (int) (((d->dart_range / d->dart_speed) * 30.0f) + 0.5f);
  bfg_shot_record.effect = new_var;
  bfg_shot_record.flags = 0x20008309;
  bfg_shot_record.word_41 = 389;
  bfg_shot_record.word_19 = 45.0f;
}
