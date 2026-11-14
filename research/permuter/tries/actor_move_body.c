/* actor_move_body: decomp-permuter's try (2026-11-14): 22 words differ from the original's, where src/actor_move_body.c has 25.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_move_body(Actor *actor, RwV3d *to)
{
  Body *body = *((void **) (((char *) actor) + 0x160));
  RwV3d p;
  p.y = body->from_actor.y;
  p.x = to->x + body->from_actor.x;
  p.y = to->y + p.y;
  p.z = to->z + body->from_actor.z;
  actor->flags = actor->flags | 0x2000000;
  body->pos = p;
}
