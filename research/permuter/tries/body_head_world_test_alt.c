/* body_head_world_test_alt: decomp-permuter's try (2026-11-13): 16 words differ from the original's, where src/body_head_world_test_alt.c has 29.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void body_head_world_test_alt(Body *b)
{
  RwV3d joint;
  RwV3d offset;
  RwV3d probe;
  float new_var2;
  RwV3d push;
  float new_var;
  float scale;
  RwV3d *frame_pos;
  if (!actor_joint_world_position(b->actor, 1001, &joint))
  {
    return;
  }
  ;
  offset.x = joint.x - (&b->frame->pos)->x;
  offset.y = joint.y - (&b->frame->pos)->y;
  new_var2 = offset.z * offset.z;
  offset.z = joint.z - (&b->frame->pos)->z;
  scale = 0.1f / vu0_sqrt(((offset.x * offset.x) + (offset.y * offset.y)) + new_var2);
  push.x = scale * offset.x;
  new_var = joint.z;
  push.y = scale * offset.y;
  push.z = scale * offset.z;
  probe.x = joint.x + push.x;
  probe.y = joint.y + push.y;
  probe.z = new_var + push.z;
  debug_draw_sphere_white(&probe, 0.15f);
}
