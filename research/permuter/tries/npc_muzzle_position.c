/* npc_muzzle_position: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/npc_muzzle_position.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int npc_muzzle_position(Actor *actor, int which, RwV3d *out)
{
  void *frame;
  RwV3d *pos;
  if (actor->anim == 0)
  {
    pos = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
  }
  else
  {
    if (which != 0)
    {
      frame = anim_find_frame_by_id(actor->anim, 3001);
    }
    else
    {
      frame = anim_find_frame_by_id(actor->anim, 3002);
    }
    if (frame)
    {
      frame_world_position(frame, out);
      return 1;
    }
    pos = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
  }
 do { out->x = pos->x; out->y = pos->y; out->z = pos->z; return 0; } while (0);
}
