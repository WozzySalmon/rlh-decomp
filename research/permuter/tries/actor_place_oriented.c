/* actor_place_oriented: decomp-permuter's try (2026-11-14): 29 words differ from the original's, where src/actor_place_oriented.c has 31.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_place_oriented(Actor *actor, RwV3d *pos, RwV3d *forward, RwV3d *up)
{
  RwV3d right;
  RwMatrix m;
  right.x = (up->y * forward->z) - (up->z * forward->y);
  right.y = (up->z * forward->x) - (up->x * forward->z);
  right.z = (up->x * forward->y) - (up->y * forward->x);
  matrix_from_axes(&m, &right, up, forward);
  actor->right.x = m.right.x;
  actor->right.y = m.right.y;
  actor->right.z = m.right.z;
  actor->up.x = m.up.x;
 do { actor->up.y = m.up.y; actor->up.z = m.up.z; } while (0);
  actor->forward.x = m.at.x;
  actor->forward.y = m.at.y;
  actor->forward.z = m.at.z;
  actor_set_body_position(actor, pos);
  body_sync_to_actor(actor);
}
