/* bfg_fire_dart: decomp-permuter's try (2026-11-16): 9 words differ from the original's, where src/bfg_fire_dart.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void bfg_fire_dart(Actor *actor)
{
  BfgData *d = (BfgData *) (((char *) actor) + 0x168);
  RwV3d pos;
  RwV3d direction;
  RwV3d *new_var;
  RwV3d up;
  RwV3d unit __attribute__((aligned(16)));
  Actor *gun;
  float cost;
  register float x asm("$f1");
  if (!(d->charge < (1.0f / ((float) (*((int *) (((char *) d) + 0x2c)))))))
  {
    bfg_bone_position(&pos, actor, 2);
    if (actor->attach)
    {
      new_var = (RwV3d *) (((char *) path_point_position(actor->attach)) + 0x20);
      if (1)
      {
      }
      x = new_var->x;
    }
    else
    {
      new_var = &actor->forward;
      x = new_var->x;
    }
    direction.x = x;
    direction.y = new_var->y;
    direction.z = new_var->z;
    new_var = &unit;
    set_vec(&up, 0.0f, 1.0f, 0.0f);
    direction.y = 0.0f;
    {
      RwV3d *u = new_var;
      u->x = direction.x;
      u->y = direction.y;
      u->z = direction.z;
    }
    unit_vector(new_var);
    {
      RwV3d *u = new_var;
      direction.x = u->x;
      direction.y = u->y;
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
