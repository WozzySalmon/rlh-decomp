/* matrix_from_direction: decomp-permuter's try (2026-11-16): 44 words differ from the original's, where src/matrix_from_direction.c has 53.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
volatile unsigned long matrix_from_direction(RwMatrix *out, RwV3d *direction)
{
  RwV3d neg;
  float n[4] __attribute__((aligned(16)));
  RwV3d c;
  float dx = direction->x;
  float dy = direction->y;
  float dz = direction->z;
  n[0] = -dz;
  n[1] = 0.0f;
  n[2] = dx;
  n[3] = 0.0f;
  neg.x = -n[0];
  neg.y = -n[1];
  asm __volatile__("lqc2 $vf5, %0\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvrsqrt Q, $vf0w, $vf4x\n\tvwaitq\n\tvmulq.xyz $vf5, $vf5, Q\n\tvnop\n\tsqc2 $vf5, %0" : "+m"(n));
  neg.z = -n[2];
  c.x = (n[1] * dz) - (n[2] * dy);
  c.y = (n[2] * dx) - (n[0] * dz);
  c.z = (n[0] * dy) - (n[1] * dx);
  matrix_from_axes(out, &neg, &c, direction);
}
