/* boss58_retreat_contact_bounce: decomp-permuter's try (2026-11-15): 23 words differ from the original's, where src/boss58_retreat_contact_bounce.c has 28.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void boss58_retreat_contact_bounce(Creature *boss, Actor *other)
{
  RwV3d boss_pos;
  RwV3d other_pos;
  RwV3d line;
  RwV3d *p;
  RwV3d *fwd;
  RwV3d *right;
  RwV3d *up;
  RwV3d *bpos;
  RwV3d *bslide;
  Body *body;
  float radius;
  float length;
  float reach;
  p = (boss->attach) ? (actor_target_position(boss->attach)) : (&boss->pos);
  boss_pos.x = p->x;
  boss_pos.y = p->y;
  boss_pos.z = p->z;
  p = (other->attach) ? (actor_target_position(other->attach)) : (&other->pos);
  other_pos.x = p->x;
  other_pos.y = p->y;
  other_pos.z = p->z;
  radius = body_radius(other) + 0.5f;
  line.y = 0.0f;
  line.x = other_pos.x - boss_pos.x;
  line.z = other_pos.z - boss_pos.z;
  length = retreat_length(&line);
  if (length < radius)
  {
    RwV3d forward;
    RwV3d out;
    RwV3d in;
    RwV3d n;
    RwMatrix m;
    line.x = line.x / length;
    line.y = line.y / length;
    line.z = line.z / length;
    if (boss->attach)
    {
      fwd = &((Actor *) boss)->forward;
      p = (RwV3d *) (((char *) path_point_position(boss->attach)) + 32);
      forward.x = p->x;
      forward.y = p->y;
      forward.z = p->z;
    }
    else
    {
      fwd = &((Actor *) boss)->forward;
      forward.x = fwd->x;
      forward.y = fwd->y;
      forward.z = fwd->z;
    }
    in.x = line.x;
    in.y = line.y;
    in.z = line.z;
    n.x = forward.x;
    n.y = forward.y;
    n.z = forward.z;
    vec3_reflect(&out, &in, &n);
    matrix_from_direction(&m, &out);
    right = &((Actor *) boss)->right;
    up = &((Actor *) boss)->up;
    right->x = m.right.x;
    right->y = m.right.y;
    right->z = m.right.z;
    body = (Body *) ((Actor *) boss)->body;
    bpos = &body->pos;
    bslide = &body->slide;
    reach = radius + radius;
    up->x = m.up.x;
    up->y = m.up.y;
    up->z = m.up.z;
    ((Actor *) boss)->forward.x = m.at.x;
    fwd->y = m.at.y;
    fwd->z = m.at.z;
    n.x = reach * out.x;
    n.y = reach * out.y;
    n.z = reach * out.z;
    boss++;
    boss--;
    in.x = other_pos.x + n.x;
    in.y = other_pos.y + n.y;
    in.z = other_pos.z + n.z;
    in.y = body->pos.y;
    bpos->x = in.x;
    bpos->y = in.y;
    bpos->z = in.z;
    body->slide_count = 10;
    boss->flags |= 0x2000000;
    bslide->x = line.x;
    bslide->y = line.y;
    bslide->z = line.z;
  }
}
