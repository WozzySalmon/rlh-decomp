/* ingame_menu_goals_tab_draw: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/ingame_menu_goals_tab_draw.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void ingame_menu_goals_tab_draw(MenuView *view)
{
  RwMatrix place;
  int new_var;
  int i = 0;
  unsigned char *pen;
  matrix_identity(&place);
  while (menu_page_models[new_var = 4][i].model != 0)
  {
    {
      int id;
      if (i < 2)
      {
        menu_model_alpha_fade((        {
          MenuPageModel *p_ = menu_page_models[0] + i;
          p_[80].model;
        }
), 64, 25);
      }
      else
        if (i == 2)
      {
        menu_model_alpha_fade(menu_page_models[4][2].model, -1, 25);
      }
      id = (      {
        MenuPageModel *p_ = menu_page_models[0] + i;
        p_[80].model;
      }
);
      if (id == 0x194)
      {
        place.pos.y = 0.07f;
        place.pos.z = -0.44f;
        ui_model_render(&place, model_records[0x194].clump, 1);
      }
      else
        if (id == 0x17f)
      {
        place.pos.x = -0.055f;
        place.right.x = 1.22f;
        place.pos.y = 0.0f;
        ui_model_render(&place, model_records[0x17f].clump, 1);
      }
      else
      {
        ui_model_render(view, (model_records + id)->clump, 1);
      }
      i++;
    }
  }

  i = 0;
  if (menu_automap_texts[72].text == 0)
  {
    return;
  }
  pen = ((unsigned char *) (&menu_automap_texts[72])) + 8;
  do
  {
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(text_colour_bright);
    if (i <= 0)
    {
      text_set_colour(text_colour_dim);
    }
    i++;
    text_from_fb_x(*((short *) (pen - 4)), *((short *) pen));
    text_layout(*((char **) (pen - 8)), 0, 0, 0, 0, 1.0f);
    pen += 12;
  }
  while ((*((char **) (pen - 8))) != 0);
}
