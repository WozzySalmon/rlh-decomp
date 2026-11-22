/* swarm_orbit: decomp-permuter's try (2026-11-22): 8 words differ from the original's, where src/swarm_orbit.c has 15.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void swarm_orbit(Actor *actor)
{
  char *d = ((char *) actor) + 0x168;
  RwV3d cur;
  RwV3d origin;
  RwV3d hive;
  RwV3d axis;
  RwV3d side;
  RwV3d off;
  RwV3d dv;
  RwV3d dvq __attribute__((aligned(16)));
  RwV3d pull;
  RwV3d *p;
  RwV3d *rgt;
  RwV3d *fwd;
  RwMatrix mat;
  float spd;
  float a;
  float lo;
  float hi;
  float *new_var;
  float len;
  float k;
  Actor *owner;
  p = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
  cur.x = p->x;
  cur.y = p->y;
  cur.z = p->z;
  origin.x = cur.x;
  origin.y = cur.y;
  origin.z = cur.z;
  owner = *((Actor **) (d + 0x24));
  p = (owner->attach) ? (actor_target_position(owner->attach)) : (&owner->pos);
  hive.x = p->x;
  hive.y = p->y;
  hive.z = p->z;
  hive.y += *((float *) (d + 0x34));
  a = *((float *) (d + 0x38));
  if (a < ((*((float *) (d + 0x34))) * 3.0f))
  {
    lo = hive.y - (a * 0.25f);
  }
  else
  {
    lo = hive.y - ((*((float *) (d + 0x34))) * 0.75f);
  }
  hi = hive.y + (a * 0.25f);
  if (actor->attach)
  {
    RwMatrix *am = path_point_position(actor->attach);
    fwd = &actor->forward;
    axis.x = am->at.x;
    p = &am->at;
    axis.y = p->y;
    axis.z = p->z;
  }
  else
  {
    fwd = &actor->forward;
    axis.x = fwd->x;
    axis.y = fwd->y;
    axis.z = fwd->z;
  }
  rgt = &actor->right;
  if (actor->attach)
  {
    RwMatrix *am = path_point_position(actor->attach);
    float tx = -am->right.x;
    float ty = -am->right.y;
    float tz = -am->right.z;
    side.x = tx;
    side.y = ty;
    side.z = tz;
  }
  else
  {
    side.x = -rgt->x;
    side.y = -rgt->y;
    side.z = -rgt->z;
  }
  spd = *((float *) (d + 0x30));
  swarm_orbit_offset(&off, &axis, &side, (float *) (d + 0x28), (float *) (d + 0x2c), &spd);
  cur.x = cur.x + off.x;
  cur.y = cur.y + off.y;
  cur.z = cur.z + off.z;
  dv.x = cur.x - hive.x;
  dv.y = cur.y - hive.y;
  dv.z = cur.z - hive.z;
  {
    RwV3d *q = &dvq;
    int t;
    q->x = dv.x;
    q->y = dv.y;
    q->z = dv.z;
    asm __volatile__("lqc2 $vf5, 0(%1)\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 %1, $vi22\n\tmtc1 %1, %0" : "=f"(len), "=r"(t) : "1"(q) : "memory");
  }
  if (a < len)
  {
    k = a / len;
    pull.x = k * dv.x;
    pull.y = k * dv.y;
    pull.z = k * dv.z;
    dvq.x = hive.x + pull.x;
    dvq.y = hive.y + pull.y;
    dvq.z = hive.z + pull.z;
    cur.z = hive.z + pull.z;
    cur.x = hive.x + pull.x;
    cur.y = hive.y + pull.y;
  }
  if (cur.y < lo)
  {
    cur.y = lo;
  }
  else
    if (hi < cur.y)
  {
    cur.y = hi;
  }
  actor->flags2 |= 0x40000;
  actor_set_body_position(actor, &cur);
  {
    float dx = cur.x - origin.x;
    float dz = cur.z - origin.z;
    float l = vu0_sqrt((dx * dx) + (dz * dz));
    axis.x = dx / l;
    axis.y = 0.0f;
    axis.z = dz / l;
  }
  matrix_from_direction(&mat, &axis);
  fwd = &actor->forward;
  p = &actor->up;
  rgt = &actor->right;
  {
    float x;
    float y;
    x = ((float *) (&mat))[0];
    y = ((float *) (&mat))[1];
    *((float *) rgt) = x;
    *(((float *) rgt) + 1) = y;
    *(((float *) rgt) + 2) = ((float *) (&mat))[2];
    x = ((float *) (&mat))[4];
    y = ((float *) (&mat))[5];
    *((float *) p) = x;
    *(((float *) p) + 1) = y;
    *(((float *) p) + 2) = ((float *) (&mat))[6];
    x = ((float *) (&mat))[8];
    y = ((float *) (&mat))[9];
    *((float *) fwd) = *(new_var = &x);
    *(((float *) fwd) + 1) = y;
    *(((float *) fwd) + 2) = ((float *) (&mat))[10];
  }
}
