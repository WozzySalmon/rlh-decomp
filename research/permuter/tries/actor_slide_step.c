/* actor_slide_step: decomp-permuter's try (2026-11-15): 47 words differ from the original's, where src/actor_slide_step.c has 48.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_slide_step(Actor *actor, float step)
{
  RwV3d *axis;
  RwV3d dir;
  if (actor->attach)
  {
    axis = path_point_position(actor->attach);
  }
  else
  {
    ;
  }
  dir.x = -(&actor->right)->x;
  dir.y = -(&actor->right)->y;
  dir.z = -(&actor->right)->z;
  actor->velocity.x += step * dir.x;
  actor->velocity.y += step * dir.y;
  actor->velocity.z += step * dir.z;
}
