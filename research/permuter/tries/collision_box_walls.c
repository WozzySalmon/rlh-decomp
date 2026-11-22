/* collision_box_walls: decomp-permuter's try (2026-11-22): 3 words differ from the original's, where src/collision_box_walls.c has 46.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void collision_box_walls(Body *b)
{
  RwV3d e;
  RwV3d p;
  RwV3d a;
  RwV3d c;
  RwV3d p1;
  RwV3d p2;
  RwV3d p3;
  RwV3d p4;
  RwMatrix *m;
  RwV3d *qat;
  RwMatrix *ma;
  RwMatrix *mb;
  RwV3d *at;
  float y0;
  float y1;
  float hz;
  float ay;
  body_place_from_matrix(b);
  if (((double) b->box_half_x) < 1e-6)
  {
    if (((double) b->box_half_z) < 1e-6)
    {
      return;
    }
    {
      float ax;
      float az;
      float ay;
      hz = b->box_half_z;
      ma = b->frame;
      at = &ma->at;
      ax = at->x;
      ay = at->y;
      az = at->z;
      e.x = hz * ax;
      e.y = hz * ay;
      e.z = hz * az;
    }
    vec_copy(&p, &b->pos);
    p.y = 0.0f;
    a.x = p.x + e.x;
    c.x = p.x - e.x;
    a.z = p.z + e.z;
    c.z = p.z - e.z;
    {
      float py;
      py = p.y;
      a.y = py + e.y;
      c.y = py - e.y;
    }
    collision_add_wall_segment(&a, &c, b->wall_kind, b->pos.y, b->pos.y + b->step);
    return;
  }
  if (((double) b->box_half_z) < 1e-6)
  {
    {
      float rz;
      float ry;
      float rx;
      mb = b->frame;
      rx = mb->right.x;
      ry = mb->right.y;
      rz = mb->right.z;
      e.z = b->box_half_x * rz;
      e.y = b->box_half_x * ry;
      e.x = b->box_half_x * rx;
    }
    vec_copy(&p, &b->pos);
    p.y = 0.0f;
    a.x = p.x + e.x;
    c.x = p.x - e.x;
    a.z = p.z + e.z;
    c.z = p.z - e.z;
    a.y = p.y + e.y;
    c.y = p.y - e.y;
    collision_add_wall_segment(&a, &c, b->wall_kind, b->pos.y, b->pos.y + b->step);
    return;
  }
  m = b->frame;
  y0 = b->pos.y;
  y1 = y0 + b->step;
  {
    float ax;
    float az;
    float hx;
    float hzz;
    float rx;
    float ry;
    float rz;
    rx = m->right.x;
    ry = m->right.y;
    rz = m->right.z;
    hx = b->box_half_x;
    rx = hx * rx;
    e.x = rx;
    {
      float ey = hx * ry;
      e.y = ey;
    }
    e.z = hx * rz;
    qat = &m->at;
    ax = qat->x;
    ay = qat->y;
    az = qat->z;
    hzz = b->box_half_z;
    ax = hzz * ax;
    p.x = ax;
    az = hzz * az;
    p.z = az;
    hzz = hzz * ay;
    p.y = hzz;
  }
  vec_copy(&a, &b->pos);
  a.y = 0.0f;
  {
    float p1x;
    float p2x;
    float pya;
    pya = a.y;
    c.y = (e.y + pya) + p.y;
    ;
    c.z = (a.z + e.z) + p.z;
    p1.y = (e.y + pya) - p.y;
    c.x = (a.x + e.x) + p.x;
    p1x = (a.x + e.x) - p.x;
    p1.x = p1x;
    p2x = (a.x - e.x) - p.x;
    p2.x = p2x;
    p2.y = (pya - e.y) - p.y;
    p1.z = (a.z + e.z) - p.z;
    p2.z = (a.z - e.z) - p.z;
    p4.y = pya - e.y;
    p3.x = (a.x - e.x) + p.x;
    p4.z = a.z - e.z;
    p3.y = (pya - e.y) + p.y;
    p3.z = (a.z - e.z) + p.z;
    p4.x = a.x - e.x;
  }
  collision_add_wall_segment(&c, &p1, b->wall_kind, y0, y1);
  collision_add_wall_segment(&p1, &p2, b->wall_kind, y0, y1);
  collision_add_wall_segment(&p2, &p3, b->wall_kind, y0, y1);
  collision_add_wall_segment(&p3, &c, b->wall_kind, y0, y1);
}
