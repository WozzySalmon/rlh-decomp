/* footprint_add: decomp-permuter's try (2026-11-16): 6 words differ from the original's, where src/footprint_add.c has 33.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void footprint_add(Actor *creature, FootprintTrail *trail, int data)
{
  RwMatrix matrix;
  float new_var2;
  RwV3d pos;
  FootprintColour colour;
  FootprintColour quad;
  int cursor;
  float new_var;
  int n;
  float forward;
  register float back asm("$f26");
  float u0;
  register float rz asm("$f5");
  register float rx asm("$f6");
  register float z0 asm("$f23");
  float x0;
  float x1;
  float z1;
  float x2;
  float z2;
  float wetness;
  if (trail == 0)
  {
    return;
  }
  if (trail->field_1bb0 == 0)
  {
    return;
  }
  if (trail->in_use == 0)
  {
    return;
  }
  cursor = trail->field_1b9c;
  if (data == 0)
  {
    actor_joint_world_matrix(creature, 1024, &matrix);
    actor_joint_world_position(creature, 1024, &pos);
  }
  else
  {
    actor_joint_world_matrix(creature, 1078, &matrix);
    actor_joint_world_position(creature, 1078, &pos);
  }
  pos.y = pos.y + 0.01f;
  trail->age[cursor] = trail->wetness;
  n = cursor * 6;
  rz = matrix.right.z;
  rx = matrix.right.x;
  if (creature->kind == 5)
  {
    forward = 0.157f;
    back = -0.335f;
  }
  else
    if (creature->type == 3)
  {
    forward = 0.224f;
    back = -0.713f;
  }
  else
    if (creature->type == 0x1a)
  {
    forward = 0.242f;
    back = -0.77f;
  }
  else
    if (creature->type == 0x19)
  {
    forward = 0.468f;
    back = -0.767f;
  }
  u0 = 0.5f;
  if (data != 0)
  {
    u0 = 0.0f;
  }
  wetness = trail->wetness;
  colour.r = trail->colour_r * wetness;
  colour.g = trail->colour_g * wetness;
  colour.b = trail->colour_b * wetness;
  colour.a = trail->colour_a * wetness;
  x0 = pos.x + (rz * forward);
  z0 = pos.z - (rx * forward);
  new_var = pos.x;
  new_var2 = pos.z;
  x1 = new_var + (rx * back);
  z1 = pos.z + (rz * back);
  z2 = z0 + (rz * back);
  x2 = x0 + (rx * back);
  quad = colour;
  footprint_set_quad(&((FootprintVertex *) trail->prints)[n++], quad, u0 + 0.0f, 0.0f, new_var, pos.y, new_var2);
  quad = colour;
  footprint_set_quad(&((FootprintVertex *) trail->prints)[n++], quad, u0 + 0.5f, 0.0f, x0, pos.y, z0);
  quad = colour;
  footprint_set_quad(&((FootprintVertex *) trail->prints)[n++], quad, u0 + 0.0f, 1.0f, x1, pos.y, z1);
  quad = colour;
  footprint_set_quad(&((FootprintVertex *) trail->prints)[n++], quad, u0 + 0.5f, 0.0f, x0, pos.y, z0);
  quad = colour;
  footprint_set_quad(&((FootprintVertex *) trail->prints)[n++], quad, u0 + 0.5f, 1.0f, x2, pos.y, z2);
  quad = colour;
  footprint_set_quad(&((FootprintVertex *) trail->prints)[n], quad, u0 + 0.0f, 1.0f, x1, pos.y, z1);
  trail->field_1b9c = (cursor > 30) ? (0) : (cursor + 1);
  if (trail->field_1ba0 < 31)
  {
    trail->field_1ba0 = trail->field_1ba0 + 1;
  }
}
