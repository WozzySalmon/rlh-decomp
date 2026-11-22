/* actor_face_point_full: decomp-permuter's try (2026-11-22): 6 words differ from the original's, where src/actor_face_point_full.c has 14.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int actor_face_point_full(Actor *actor, RwMatrix *out, RwV3d *dir)
{
  RwV3d up;
  RwV3d copy;
  RwV3d up2;
  RwV3d *p;
  float *pv;
  float x;
  up.x = 0.0f;
  up.y = 1.0f;
  up.z = 0.0f;
  if (actor->turn_mode & 1)
  {
    copy.x = dir->x;
    copy.y = dir->y;
    copy.z = dir->z;
    up2.x = up.x;
    p = &copy;
    up2.y = up.y;
    up2.z = up.z;
    actor_face_direction(out, p, &up2);
  }
  else
    if (actor->turn_mode & 2)
  {
    actor_matrix_look_along(out, dir, &up);
  }
  else
    if (actor->turn_mode & 4)
  {
    if (actor->attach)
    {
      p = (RwV3d *) (((char *) path_point_position(actor->attach)) + 0x10);
      x = p->x;
    }
    else
    {
      x = actor->up.x;
      p = &actor->up;
    }
    copy.x = x;
    copy.y = p->y;
    copy.z = p->z;
    pv = (float *) p;
    {
      float t0 = pv[0];
      float t1 = pv[1];
      float t2 = pv[2];
      up.x = t0;
      up.y = t1;
      up.z = t2;
    }
  }
  return actor_matrix_look_along(out, dir, &up);
}
