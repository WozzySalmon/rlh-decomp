/* shadow_im2d_vertex_set: decomp-permuter's try (2026-11-15): 11 words differ from the original's, where src/shadow_im2d_vertex_set.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void shadow_im2d_vertex_set(ShadowBorderVertex *vertex, unsigned int colour, float u, float v, float x, float y, float z)
{
  volatile unsigned long pad;
  unsigned char *c = (unsigned char *) (&colour);
  ShadowBorderVertex *new_var3;
  RwV3d position;
  unsigned char new_var;
  unsigned char new_var2;
  unsigned long new_var4;
  new_var4 = c[2];
  new_var3 = vertex;
  do
  {
    vertex->colour[0] = new_var4;
    new_var2 = c[0];
    new_var3->colour[1] = c[1];
    new_var = c[3];
    new_var3->colour[2] = new_var2;
    new_var3->colour[3] = new_var;
    vertex->u = u;
  }
  while (0);
  new_var3->v = v;
  position.x = x;
  position.y = y;
  position.z = z;
  vertex->position = position;
}
