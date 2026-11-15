/* actor_start_idle: decomp-permuter's try (2026-11-15): 11 words differ from the original's, where src/actor_start_idle.c has 16.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_start_idle(Actor *actor)
{
  float new_var;
  float new_var3[2];
  if (1)
  {
    if (actor->anim->clip != 1)
    {
      actor_start_clip(actor, 1, 0x11);
    }
    if (actor)
    {
      new_var = new_var3[1];
      new_var3[0] = 0;
      new_var3[1] = 0.0f;
      actor->velocity.y = new_var;
      actor->velocity.x = new_var3[0];
      actor->anim += 0;
      actor->velocity.z = new_var3[1];
    }
    else
    {
      new_var3[0] = 0;
      new_var = new_var3[1];
      new_var3[1] = 0.0f;
      actor->velocity.y = new_var;
      actor->velocity.x = new_var3[0];
      actor->anim += 0;
      actor->velocity.z = new_var3[1];
    }
  }
}
