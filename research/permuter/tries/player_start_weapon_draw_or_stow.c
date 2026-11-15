/* player_start_weapon_draw_or_stow: decomp-permuter's try (2026-11-15): 16 words differ from the original's, where src/player_start_weapon_draw_or_stow.c has 40.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int player_start_weapon_draw_or_stow(Player *p, int state, int check_pistol)
{
  int new_var;
  char new_var3;
  int new_var4;
  Player *new_var2;
  new_var3 = 2;
  p->state = state;
  player_start_clip_unless_playing(p, 1, 1);
  new_var4 = 0x12;
  new_var = 0x11f;
  if (!actor_is_weapon(p->weapon))
  {
    return 0;
  }
  if (check_pistol && (p->weapon_type == new_var))
  {
    return 0;
  }
  p->upper_request = new_var3;
  p->actor.anim->state = 0x16;
  new_var2 = p;
  player_start_clip_unless_playing(new_var2, 1, 1);
  p->state_return = state;
  new_var2->state = new_var4;
  return 1;
}
