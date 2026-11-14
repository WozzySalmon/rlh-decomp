/* automap_page_draw: decomp-permuter's try (2026-11-14): 21 words differ from the original's, where src/automap_page_draw.c has 46.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void automap_page_draw(MenuView *view)
{
  int i = 0;
  MenuPageText *line;
  if (menu_automap_models[0].model != 0)
  {
    do
    {
      ui_model_render(view, model_records[menu_automap_models[i].model].clump, 1);
      i++;
 do { } while (0);
    }
    while (menu_automap_models[i].model != 0);
  }
  if (menu_automap_texts[0].text != 0)
  {
    line = menu_automap_texts;
    line++;
    do
    {
      text_set_clip(10, 10, 438, 630);
      text_set_colour(text_colour_bright);
      text_from_fb_x(line->x, line->y);
      text_layout(line->text, 0, 0, 0, 0, 1.0f);
    }
    while (line->text != 0);
  }
  gs_reg_set(1, 1);
  hud_end();
  screen22_draw();
}
