/* body_offset_position: decomp-permuter's try (2026-11-13): 16 words differ from the original's, where src/body_offset_position.c has 17.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void body_offset_position(RwV3d *out, Actor *actor)
{
  Body *body = *((void **) (((char *) actor) + 0x160));
  float new_var;
 do { if (&body->from_actor) { new_var = body->from_actor.z; out->x = body->pos.x - body->from_actor.x; out->y = body->pos.y - body->from_actor.y; out->z = body->pos.z - new_var; } else { new_var = body->from_actor.z; out->x = body->pos.x - body->from_actor.x; out->y = body->pos.y - body->from_actor.y; out->z = body->pos.z - new_var; } } while (0);
}
