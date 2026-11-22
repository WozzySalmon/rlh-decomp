/* door_start_close: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/door_start_close.c had 19 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void door_start_close(Actor *actor)
{
  Actor **new_var;
  DoorData *d = (DoorData *) (((char *) actor) + 0x168);
  int state;
  if (actor->anim)
  {
    if (actor->anim->frame == 0)
    {
      actor->anim->playing = 0;
      return;
    }
  }
  state = *((int *) (((char *) (*(new_var = &actor))) + 0x270));
  if ((state == 0) || (state == 0x8004))
  {
    return;
  }
  if ((d->blocked == 0) && (state == 4))
  {
    return;
  }
  if (actor->model == 0x2d3)
  {
    d->blocked = door_blocked_check(actor);
  }
  if (d->blocked)
  {
    return;
  }
  if ((actor->anim && (((*((long *) (&actor->anim->mode))) & 6) == 2)) && (!actor_clip_done(actor)))
  {
    if (actor->anim)
    {
      actor->anim->mode |= 4;
    }
    return;
  }
  if (actor->model)
  {
    actor_start_clip(actor, 0x68, 6);
  }
  actor_play_sound(d->close_sound, actor, 0, 0.0f, 0.0f, 0);
}
