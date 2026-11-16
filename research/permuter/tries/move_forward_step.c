/* move_forward_step: decomp-permuter's try (2026-11-16): 39 words differ from the original's, where src/move_forward_step.c has 40.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void move_forward_step(Actor *actor, float step)
{
  RwV3d *axis;
  RwV3d dir;
  char *new_var;
 do { if (actor->attach) { new_var = ((char *) path_point_position(actor->attach)) + 0x20; axis = (RwV3d *) new_var; } else if (1) { axis = &actor->forward; } ; actor->velocity.x += step * (*axis).x; actor->velocity.y += step * (*axis).y; } while (0);
  actor->velocity.z += step * (*axis).z;
}
