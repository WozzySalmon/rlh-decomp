/* impact_random_perpendicular_pair: decomp-permuter's try (2026-11-22): 36 words differ from the original's, where src/impact_random_perpendicular_pair.c has 37.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void impact_random_perpendicular_pair(RwV3d *axis, RwV3d *a, RwV3d *b)
{
  float new_var;
  Slot S[2] __attribute__((aligned(16)));
  float len2;
  RwV3d *t = &S[1].v;
  float ty;
  float tz;
  do
  {
    S[0].v.x = (float) rand();
    S[0].v.y = (float) rand();
    S[0].v.z = (float) rand();
    a->x = (axis->y * S[0].v.z) - (axis->z * S[0].v.y);
    a->y = (axis->z * S[0].v.x) - (axis->x * S[0].v.z);
    a->z = (axis->x * S[0].v.y) - (axis->y * S[0].v.x);
    len2 = ((S[0].v.x * S[0].v.x) + (S[0].v.y * S[0].v.y)) + (S[0].v.z * S[0].v.z);
  }
  while (((double) len2) < 1e-6);
  b->x = (axis->y * a->z) - (axis->z * a->y);
  b->y = (axis->z * a->x) - (axis->x * a->z);
  b->z = (axis->x * a->y) - (axis->y * a->x);
  ty = b->y;
  tz = b->z;
  S[1].v.x = b->x;
  t->y = ty;
  t->z = tz;
  asm __volatile__("lqc2 $vf5, 0(%0)\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvrsqrt Q, $vf0w, $vf4x\n\tvwaitq\n\tvmulq.xyz $vf5, $vf5, Q\n\tvnop\n\tsqc2 $vf5, 0(%0)" : : "r"(t) : "memory");
  b->x = S[1].v.x;
  b->y = t->y;
  new_var = a->x;
  b->z = t->z;
  S[1].v.x = new_var;
  t->y = a->y;
  t->z = a->z;
  asm __volatile__("lqc2 $vf5, 0(%0)\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvrsqrt Q, $vf0w, $vf4x\n\tvwaitq\n\tvmulq.xyz $vf5, $vf5, Q\n\tvnop\n\tsqc2 $vf5, 0(%0)" : : "r"(t) : "memory");
  a->x = S[1].v.x;
  a->y = t->y;
  a->z = t->z;
}
