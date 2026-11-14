/* player_reload_pending: decomp-permuter's try (2026-11-14): 42 words differ from the original's, where src/player_reload_pending.c has 51.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int player_reload_pending(Player *p)
{
  Actor *new_var2;
  WeaponRow *row = &weapon_rows[p->weapon_type + -0x11f];
  Player *new_var3;
  int new_var4[2];
  WeaponRow *new_var;
  new_var2 = &new_var3->actor;
  new_var4[1] = (int) (&new_var4[0]);
  if (p->actor.anim->upper_clip != row->reload_clip)
  {
    actor_start_clip(&p->actor, row->reload_clip, 2);
  }
  new_var3 = p;
  if (actor_upper_event(&new_var3->actor))
  {
    new_var = row;
    new_var4[0] = new_var->pending_reload;
    actor_send_message(&new_var3->weapon->actor, &new_var3->actor, 0x19, new_var4[1], 0);
  }
  if (actor_upper_done(new_var2))
  {
    new_var3->actor.anim->upper_playing = 1;
    new_var3->actor.anim->state = 3;
    return 1;
  }
  return 0;
}
