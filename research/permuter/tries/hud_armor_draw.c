/* hud_armor_draw: decomp-permuter's try (2026-11-22): 23 words differ from the original's, where src/hud_armor_draw.c has 28.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void hud_armor_draw(float y)
{
  RwMatrix m;
  RwRGBA from = *((RwRGBA *) hud_armour_colour);
  Player *player = (Player *) controlled_actor;
  RwRGBA to = *((RwRGBA *) hud_armour_colour);
  int colour[4];
  float fraction;
  int count;
  int i;
  fraction = ((float) ((int) player->saved_224)) / 10.0f;
  count = ((int) player->saved_224) / 2;
  matrix_identity(&m);
  y = y + 0.192f;
  m.pos.x = 0.084f;
  m.pos.y = y;
  m.pos.z = -0.44f;
  if (player_last_ammo)
  {
    memset(colour, 0, 16);
    {
      int flash[4] = {48, 0, 255, 64};
      unsigned char lerped[4];
      int a;
      int b;
      int g;
      int r;
      if (hud_flash_phase >= 0)
      {
        r = flash[0];
        g = flash[1];
        b = flash[2];
        a = flash[3];
      }
      else
      {
        ((LerpColourFn) hud_lerp_colour)((unsigned char *) (&from), (unsigned char *) (&to), 2.0f, 369, 1, 0, lerped);
        r = lerped[0];
        g = lerped[1];
        b = lerped[2];
        a = lerped[3];
      }
 do { colour[0] = r; } while (0);
      colour[1] = g;
      colour[2] = b;
      colour[3] = a;
    }
    hud_fade_colour(369, colour, hud_flash_left + 1);
  }
  else
  {
    ((LerpColourFn) hud_lerp_colour)((unsigned char *) (&from), (unsigned char *) (&to), fraction, 369, 0, 1, 0);
  }
  for (i = 0; i < count; i++)
  {
    m.pos.x = m.pos.x + 0.006f;
    ui_model_render(&m, model_records[369].clump, 1);
  }

}
