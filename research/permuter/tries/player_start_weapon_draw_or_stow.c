/* player_start_weapon_draw_or_stow: decomp-permuter's try (2026-11-13): 20 words differ from the original's, where src/player_start_weapon_draw_or_stow.c has 40.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int player_start_weapon_draw_or_stow(Player *p, int state, int check_pistol)
{
  int new_var;
  p->state = state;
  player_start_clip_unless_playing(p, 1, 1);
  new_var = 0x11f;
  if (!actor_is_weapon(p->weapon))
  {
    return 0;
  }
  if (check_pistol && (p->weapon_type == new_var))
  {
    return 0;
  }
  p->upper_request = 2;
  p->actor.anim->state = 0x16;
  player_start_clip_unless_playing(p, 1, 1);
  p->state_return = state;
  p->state = 0x12;
  return 1;
}
