/* bfg_fire_dart: decomp-permuter's try (2026-11-10): 121 words differ from the original's, where src/bfg_fire_dart.c has 123.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void bfg_fire_dart(Actor *actor)
{
  BfgData *d = (BfgData *) (((char *) actor) + 0x168);
  float new_var;
  RwV3d pos;
  RwV3d direction;
  RwV3d up;
  RwV3d unit __attribute__((aligned(16)));
  RwV3d *v;
  Actor *gun;
  float cost;
  register float x asm("$f1");
  if (!(d->charge < (1.0f / ((float) (*((int *) (((char *) d) + 0x2c)))))))
  {
    new_var = 0.0f;
    bfg_bone_position(&pos, actor, 2);
    if (actor->attach)
    {
      v = (RwV3d *) (((char *) path_point_position(actor->attach)) + 0x20);
      x = v->x;
    }
    else
    {
      v = &actor->forward;
      x = v->x;
    }
    direction.x = x;
    direction.y = v->y;
    direction.z = v->z;
    set_vec(&up, new_var, 1.0f, new_var);
    direction.y = new_var;
    {
      RwV3d *u = &unit;
      u->x = direction.x;
      u->y = direction.y;
      u->z = direction.z;
    }
    unit_vector(&unit);
    {
      RwV3d *u = &unit;
      if (1)
      {
        direction.x = u->x;
        direction.y = u->y;
      }
      direction.z = u->z;
    }
    {
      RwMatrix matrix;
      actor_matrix_look_along(&matrix, &direction, &up);
      gun = d->dart_gun;
      copy_vec(&gun->right, &matrix.right);
      gun->flags |= 0x2000000;
      copy_vec(&gun->up, &matrix.up);
      copy_vec(&gun->forward, &matrix.at);
      copy_vec(&gun->pos, &pos);
    }
    cost = 1.0f / ((float) (*((int *) (((char *) d) + 0x2c))));
    d->charge = d->charge - cost;
    weapon_hitscan((Weapon *) gun, &pos, &direction, controlled_actor, (int) (&bfg_dart_record));
    *((int *) (((char *) actor) + 0x270)) = 1;
  }
}
