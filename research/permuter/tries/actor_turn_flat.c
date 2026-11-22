/* actor_turn_flat: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/actor_turn_flat.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int actor_turn_flat(Actor *actor, RwV3d *point, int away, float step)
{
  RwV3d pos;
  RwV3d D;
  float t[4] __attribute__((aligned(16)));
  float *pa = t;
  {
    RwV3d dir;
    RwMatrix out;
    RwV3d *src;
    int reached;
    v3copy(&pos, &actor->pos);
    D.x = point->x - pos.x;
    D.y = 0.0f;
    D.z = point->z - pos.z;
    t[0] = D.x;
    pa[1] = D.y;
    pa[2] = D.z;
    asm __volatile__("lqc2 $vf5, 0(%0)\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvrsqrt Q, $vf0w, $vf4x\n\tvwaitq\n\tvmulq.xyz $vf5, $vf5, Q\n\tvnop\n\tsqc2 $vf5, 0(%0)" : : "r"(pa) : "memory");
    D.x = t[0];
    D.y = pa[1];
    D.z = pa[2];
    {
      float x;
      if (actor->attach)
      {
        src = (RwV3d *) (((char *) path_point_position(actor->attach)) + 0x20);
        x = src->x;
      }
      else
      {
        src = &actor->forward;
        x = src->x;
      }
 do { (*((RwV3d *) t)).y = src->y; (*((RwV3d *) t)).x = x; } while (0);
      (*((RwV3d *) t)).z = src->z;
      (*((RwV3d *) t)).y = 0.0f;
    }
    if (away)
    {
      dir.x = -D.x;
      dir.y = -D.y;
      dir.z = -D.z;
      D.x = dir.x;
      D.y = dir.y;
      D.z = dir.z;
    }
    reached = 0;
    if (vec3_angle_between(&(*((RwV3d *) t)), &D) < step)
    {
      reached = 1;
      (*((RwV3d *) t)).x = D.x;
      (*((RwV3d *) t)).y = D.y;
      (*((RwV3d *) t)).z = D.z;
    }
    else
    {
      float ca[4] __attribute__((aligned(16)));
      float sv[4] __attribute__((aligned(16)));
      float perp[4] __attribute__((aligned(16)));
      float sign;
      float s;
      float c;
      float cy;
      int idx;
      dir.x = ((*((RwV3d *) t)).y * D.z) - (D.y * (*((RwV3d *) t)).z);
      cy = -(((*((RwV3d *) t)).x * D.z) - (D.x * (*((RwV3d *) t)).z));
      dir.y = cy;
      dir.z = ((*((RwV3d *) t)).x * D.y) - (D.x * (*((RwV3d *) t)).y);
      sign = (0.0f <= cy) ? (1.0f) : (-1.0f);
      idx = ((int) (((sign * step) * 2048.0f) / 6.2831855f)) & 0x7ff;
      c = cos_table[idx];
      s = sin_table[idx];
      ca[0] = c * (*((RwV3d *) t)).x;
      ca[1] = c * (*((RwV3d *) t)).y;
      ca[2] = c * (*((RwV3d *) t)).z;
      perp[0] = (*((RwV3d *) t)).z;
      perp[1] = 0.0f;
      perp[2] = -(*((RwV3d *) t)).x;
      sv[0] = s * perp[0];
      sv[1] = s * perp[1];
      sv[2] = s * perp[2];
      dir.x = ca[0] + sv[0];
      dir.y = ca[1] + sv[1];
      dir.z = ca[2] + sv[2];
      (*((RwV3d *) t)).x = dir.x;
      (*((RwV3d *) t)).y = dir.y;
      (*((RwV3d *) t)).z = dir.z;
    }
    dir.x = (*((RwV3d *) t)).x;
    dir.y = (*((RwV3d *) t)).y;
    dir.z = (*((RwV3d *) t)).z;
    {
      RwV3d up;
      RwV3d *upu = &up;
      up.x = 0.0f;
      upu->y = 1.0f;
      up.z = 0.0f;
      if (actor_face_direction(&out, &dir, upu))
      {
        v3copy(&actor->right, &out.right);
        v3copy(&actor->up, &out.up);
        v3copy(&actor->forward, &out.at);
        return reached;
      }
    }
    return 0;
  }
}
