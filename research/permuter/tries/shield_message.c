/* shield_message: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/shield_message.c has 6.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int shield_message(Actor *self, Actor *sender, int message, void *data, void *reply)
{
  Actor *actor = self;
  char *d = ((char *) actor) + 0x168;
  Actor *owner;
  RwV3d vec;
  RwV3d dir;
  RwV3d tmp;
  RwMatrix inverse;
  RwMatrix world;
  float dx;
  float dy;
  float dz;
  RwV3d *from;
  RwV3d *to;
  switch (message)
  {
    case 0x0a:
      if ((*((int *) (d + 0x2c))) > 0)
    {
      if (!shield_type_counts(((int *) data)[1]))
      {
        return 1;
      }
      owner = *((Actor **) (d + 0x38));
      if (!owner)
      {
        return 1;
      }
      if ((--(*((int *) (d + 0x2c)))) > 0)
      {
        *((float *) (d + 0x34)) = *((float *) (d + 0x28));
      }
      else
      {
        *((int *) (d + 0x34)) = 0;
      }
      from = (sender->attach) ? (actor_target_position(sender->attach)) : (&sender->pos);
      to = (owner->attach) ? (actor_target_position(owner->attach)) : (&owner->pos);
      dx = from->x - to->x;
      dy = from->y - to->y;
      dz = from->z - to->z;
      dir.x = dx;
      dir.y = dy;
      dir.z = dz;
      vec3_normalize_unguarded(&dir);
      dir.x *= shield_hit_distance;
      dir.y *= shield_hit_distance;
      dir.z *= shield_hit_distance;
      tmp = dir;
      vec = tmp;
      vec.y += owner->height * 0.5f;
      frame_copy_matrix(&world, (owner->attach) ? (path_point_position(owner->attach)) : ((RwMatrix *) (&owner->right)));
      RwMatrixInvert(&inverse, &world);
      RwV3dTransformVectors(&vec, &vec, 1, &inverse);
      shield_flash(*((Actor **) (d + 0x38)), &vec, shield_flash_a, shield_flash_b, shield_flash_c);
    }
    else
      if (*((Actor **) (d + 0x38)))
    {
      ((int (*)(Actor *, Actor *, int, int)) actor_send_message)(*((Actor **) (d + 0x38)), sender, 10, (int) data);
    }
      return 1;

    case 0x21:
      if ((*((int *) (d + 0x2c))) < (*((int *) (d + 0x18))))
    {
      *((int *) (d + 0x2c)) = (((*((int *) (d + 0x2c))) + ((int) data)) < (*((int *) (d + 0x18)))) ? ((*((int *) (d + 0x2c))) + ((int) data)) : (*((int *) (d + 0x18)));
      actor_send_message(sender, actor, 34, 0, 0);
    }
    else
    {
      actor_send_message(sender, actor, 35, 0, 0);
    }
      break;

    case 0x72:
      switch (*((int *) data))
    {
      case 0:
        *((int *) data) = (*((int *) (d + 0x2c))) < 1;
        break;

      case 1:
        *((int *) data) = (*((float *) (d + 0x34))) <= 0.0f;
        break;

      reply = d;
      case 7:
        *((int *) data) = (*((int *) (reply + 0x2c))) < (*((int *) (reply + 0x18)));
        break;

      default:
        return 0;

    }

      break;

    default:
      return 0;

  }

  return 1;
}
