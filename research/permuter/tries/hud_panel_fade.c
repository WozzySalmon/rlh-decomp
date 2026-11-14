/* hud_panel_fade: decomp-permuter's try (2026-11-13): 37 words differ from the original's, where src/hud_panel_fade.c has 38.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int hud_panel_fade(void)
{
  int new_var;
  int new_var2;
  Player *player;
  int result = 0;
  int health;
  if ((((Player *) controlled_actor)->armed != 0) || (((Player *) controlled_actor)->actor.anim->state == 25))
  {
    hud_panel_timer = 255;
  }
  health = *((short *) (((char *) player) + 0x26c));
  new_var = health;
  if (new_var != hud_panel_last_health)
  {
    hud_panel_last_health = health;
    hud_panel_timer = 255;
  }
  hud_panel_last_charges = player->saved_224;
  if (((int) ((Player *) controlled_actor)->saved_224) != hud_panel_last_charges)
  {
    hud_panel_timer = 255;
  }
  new_var2 = hud_panel_timer > 0;
  if (new_var2)
  {
    result = hud_panel_timer;
    hud_panel_timer = result;
    hud_panel_timer = hud_panel_timer - 1;
  }
  return result;
}
