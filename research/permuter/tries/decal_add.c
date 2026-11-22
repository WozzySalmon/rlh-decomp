/* decal_add: decomp-permuter's try (2026-11-22): 113 words differ from the original's, where src/decal_add.c has 121.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void decal_add(RwV3d *position, int kind, RwV3d *normal, unsigned char *colour_a, unsigned char *colour_b, float size)
{
  Decal *decal;
  DecalVertex *vertices;
  DecalVertex *v;
  RwV3d axis_u;
  RwV3d axis_v;
  RwV3d centre;
  RwV3d n;
  RwV3d b;
  RwV3d a;
  RwV3d d;
  RwV3d c;
  float cell_u;
  float cell_v;
  int col;
  int row;
  void **texture = (void **) bitmap_slots[1];
  if (texture == 0)
  {
    return;
  }
  decal = &decal_slots[decal_next];
  decal->texture = *texture;
  col = kind % 4;
  row = (kind / 4) % 4;
  decal->alpha = colour_a[3];
  v3_copy(&n, normal);
  random_cross_axes(normal, &axis_u, &axis_v);
  cell_u = (float) col;
  cell_v = (float) row;
  v3_scale(&n, &n, 0.01f);
  v3_add(&centre, position, &n);
  v3_scale(&axis_v, &axis_v, size);
  v3_scale(&axis_u, &axis_u, size);
  quad_corners(&a, &b, &c, &d, &centre, &axis_v, &axis_u);
  cell_u = cell_u * 0.25f;
  cell_v = cell_v * 0.25f;
  vertices = decal_vertices[decal_next];
  decal->vertices = vertices;
  v = vertices;
  do
  {
    RwV3d copy;
    unsigned char *bytes = v->colour;
    bytes[0] = colour_a[2];
    bytes[1] = colour_a[1];
    bytes[2] = colour_a[0];
    bytes[3] = colour_a[3];
 do { v->u = cell_u; } while (0);
    v->v = cell_v;
    copy.x = (&a)->x;
    copy.y = (&a)->y;
    copy.z = (&a)->z;
    v->pos = copy;
  }
  while (0);
  v++;
  do
  {
    RwV3d copy;
    unsigned char *bytes = v->colour;
    bytes[0] = colour_a[2];
    bytes[1] = colour_a[1];
    bytes[2] = colour_a[0];
    bytes[3] = colour_a[3];
    v->u = cell_u + 0.25f;
    v->v = cell_v;
    copy.x = (&d)->x;
    copy.y = (&d)->y;
    copy.z = (&d)->z;
    v->pos = copy;
  }
  while (0);
  v++;
  do
  {
    RwV3d copy;
    unsigned char *bytes = v->colour;
    bytes[0] = colour_a[2];
    bytes[1] = colour_a[1];
    bytes[2] = colour_a[0];
    bytes[3] = colour_a[3];
    v->u = cell_u;
    v->v = cell_v + 0.25f;
    copy.x = (&b)->x;
    copy.y = (&b)->y;
    copy.z = (&b)->z;
    v->pos = copy;
  }
  while (0);
  v++;
  do
  {
    RwV3d copy;
    unsigned char *bytes = v->colour;
    bytes[0] = colour_a[2];
    bytes[1] = colour_a[1];
    bytes[2] = colour_a[0];
    bytes[3] = colour_a[3];
    v->u = cell_u + 0.25f;
    v->v = cell_v;
    copy.x = (&d)->x;
    copy.y = (&d)->y;
    copy.z = (&d)->z;
    v->pos = copy;
  }
  while (0);
  v++;
  do
  {
    RwV3d copy;
    unsigned char *bytes = v->colour;
    bytes[0] = colour_a[2];
    bytes[1] = colour_a[1];
    bytes[2] = colour_a[0];
    bytes[3] = colour_a[3];
    v->u = cell_u + 0.25f;
    v->v = cell_v + 0.25f;
    copy.x = (&c)->x;
    copy.y = (&c)->y;
    copy.z = (&c)->z;
    v->pos = copy;
  }
  while (0);
  v++;
  do
  {
    RwV3d copy;
    unsigned char *bytes = v->colour;
    bytes[0] = colour_a[2];
    bytes[1] = colour_a[1];
    bytes[2] = colour_a[0];
    bytes[3] = colour_a[3];
    v->u = cell_u;
    v->v = cell_v + 0.25f;
    copy.x = (&b)->x;
    copy.y = (&b)->y;
    copy.z = (&b)->z;
    v->pos = copy;
  }
  while (0);
  if (colour_b != 0)
  {
    decal->second_scale = 2.0f;
    *((RwRGBA *) decal->colour_a) = *((RwRGBA *) colour_a);
    *((RwRGBA *) decal->colour_b) = *((RwRGBA *) colour_b);
  }
  decal_next = (decal_next + 1) % 256;
}
