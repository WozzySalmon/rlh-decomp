/* camera_set_focus_actor: decomp-permuter's try (2026-11-16): 23 words differ from the original's, where src/camera_set_focus_actor.c has 35.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int camera_set_focus_actor(Actor *actor)
{
  Actor *old = camera_focus_actor;
  if (old == actor)
  {
    return 0;
  }
  if (old)
  {
    actor_send_message(old, actor, 0, 0, 0);
    old = camera_focus_actor;
  }
  camera_focus_previous = old;
  if (old)
  {
    if (((*((int *) (((char *) actor) + 0x24))) == 0x43) && ((*((int *) (((char *) old) + 0x24))) == 0x43))
    {
      return 1;
      camera_focus_actor = actor;
    }
    camera_focus_reset(0);
  }
  return 1;
}
