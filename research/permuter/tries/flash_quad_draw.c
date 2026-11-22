/* flash_quad_draw: decomp-permuter's try (2026-11-22): 143 words differ from the original's, where src/flash_quad_draw.c has 168.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void flash_quad_draw(Im3DVertex *vertices, int spin, RwV3d *position, Vec4f *colour, float size, float u0, float v0, float u1, float v1, RwMatrix *matrix)
{
  Vec4f tint;
  Vec4f *tp = &tint;
  Vec4f corner[4];
  float sa;
  float cb;
  float dx1;
  float dy1;
  float dz1;
  float dx2;
  float dy2;
  float dz2;
  float *new_var;
  *tp = *colour;
  if (spin > 0)
  {
    sa = size * sin_table[spin & 0x7ff];
    cb = size * cos_table[spin & 0x7ff];
  }
  else
  {
    sa = 0.0f;
    cb = size;
  }
  dx2 = (matrix->right.x * cb) - (sa * matrix->right.y);
  dy2 = (matrix->up.x * cb) - (sa * matrix->up.y);
  dz2 = (matrix->at.x * cb) - (sa * matrix->at.y);
  dx1 = (matrix->right.x * sa) + (cb * matrix->right.y);
  dy1 = (matrix->up.x * sa) + (cb * matrix->up.y);
  dz1 = (matrix->at.x * sa) + (cb * matrix->at.y);
  corner[3].v[0] = dx1 + position->x;
  corner[3].v[1] = dy1 + position->y;
  corner[3].v[2] = dz1 + position->z;
  corner[1].v[0] = (-dx2) + position->x;
  corner[1].v[1] = (-dy2) + position->y;
  corner[1].v[2] = (-dz2) + position->z;
  corner[0].v[0] = (-dx1) + position->x;
  corner[0].v[1] = (-dy1) + position->y;
  new_var = &tp->v[1];
  corner[0].v[2] = (-dz1) + position->z;
  corner[2].v[0] = dx2 + position->x;
  corner[2].v[1] = dy2 + position->y;
  corner[2].v[2] = dz2 + position->z;
  do
  {
    RwV3d copy;
    unsigned char *c = vertices->colour;
    c[0] = (unsigned char) tp->v[0];
    c[1] = (unsigned char) (*new_var);
    c[2] = (unsigned char) tp->v[2];
    c[3] = (unsigned char) tp->v[3];
    vertices->u = u0;
    vertices->v = v0;
    copy.x = (&corner[3])->v[0];
    copy.y = (&corner[3])->v[1];
    copy.z = (&corner[3])->v[2];
    vertices->position = copy;
  }
  while (0);
  vertices++;
  do
  {
    RwV3d copy;
    unsigned char *c = vertices->colour;
    c[0] = (unsigned char) tp->v[0];
    c[1] = (unsigned char) (*new_var);
    c[2] = (unsigned char) tp->v[2];
    c[3] = (unsigned char) tp->v[3];
    vertices->u = u1;
    vertices->v = v0;
    copy.x = (&corner[2])->v[0];
    copy.y = (&corner[2])->v[1];
    copy.z = (&corner[2])->v[2];
    vertices->position = copy;
  }
  while (0);
  vertices++;
  do
  {
    RwV3d copy;
    unsigned char *c = vertices->colour;
    c[0] = (unsigned char) tp->v[0];
    c[1] = (unsigned char) (*new_var);
    c[2] = (unsigned char) tp->v[2];
    c[3] = (unsigned char) tp->v[3];
    vertices->u = u1;
    vertices->v = v1;
    copy.x = (&corner[0])->v[0];
    copy.y = (&corner[0])->v[1];
    copy.z = (&corner[0])->v[2];
    vertices->position = copy;
  }
  while (0);
  vertices++;
  do
  {
    RwV3d copy;
    unsigned char *c = vertices->colour;
    c[0] = (unsigned char) tp->v[0];
    c[1] = (unsigned char) tp->v[1];
    c[2] = (unsigned char) tp->v[2];
    c[3] = (unsigned char) tp->v[3];
    vertices->u = u0;
    vertices->v = v0;
    copy.x = (&corner[3])->v[0];
    copy.y = (&corner[3])->v[1];
    copy.z = (&corner[3])->v[2];
    vertices->position = copy;
  }
  while (0);
  vertices++;
  do
  {
    RwV3d copy;
    unsigned char *c = vertices->colour;
    c[0] = (unsigned char) tp->v[0];
    c[1] = (unsigned char) (*new_var);
    c[2] = (unsigned char) tp->v[2];
    c[3] = (unsigned char) tp->v[3];
    vertices->u = u1;
    vertices->v = v1;
    copy.x = (&corner[0])->v[0];
    copy.y = (&corner[0])->v[1];
    copy.z = (&corner[0])->v[2];
    vertices->position = copy;
  }
  while (0);
  vertices++;
  do
  {
    RwV3d copy;
    unsigned char *c = vertices->colour;
    c[0] = (unsigned char) tp->v[0];
    c[1] = (unsigned char) (*new_var);
    c[2] = (unsigned char) tp->v[2];
    c[3] = (unsigned char) tp->v[3];
    vertices->u = u0;
    vertices->v = v1;
 do { copy.x = (&corner[1])->v[0]; } while (0);
    copy.y = (&corner[1])->v[1];
    copy.z = (&corner[1])->v[2];
    vertices->position = copy;
  }
  while (0);
}
